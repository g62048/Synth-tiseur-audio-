#include "audio/AudioGenerator.h"
#include "audio/Oscillator.h"
#include "audio/Envelope.h"
#include "audio/Filter.h"
#include "audio/Delay.h"
#include <cmath>
#include <iostream>
#include <algorithm>

// Constructor
AudioGenerator::AudioGenerator() : stream(nullptr) {
    // Initialize audio modules
    oscillator1 = std::make_unique<Oscillator>();
    oscillator2 = std::make_unique<Oscillator>();
    envelope = std::make_unique<Envelope>(SAMPLE_RATE);
    filter = std::make_unique<Filter>(SAMPLE_RATE);
    delay = std::make_unique<Delay>(SAMPLE_RATE);

    // Oscillator 2 always uses sawtooth waveform
    oscillator2->setWaveform(Oscillator::SAW);
}

// Destructor (properly closes the audio stream)
AudioGenerator::~AudioGenerator() {
    if (stream) {
        Pa_StopStream(stream);
        Pa_CloseStream(stream);
        Pa_Terminate();
    }
}

void AudioGenerator::init() {
    PaError errorInit = Pa_Initialize();
    if (errorInit != paNoError) {
        std::cerr << "PortAudio error in Pa_Initialize(): "
                  << Pa_GetErrorText(errorInit) << std::endl;
        return;
    }

    PaError errorStream = Pa_OpenDefaultStream(&stream,
                                               0, // No input (microphone)
                                               2, // 2 output channels (stereo)
                                               paFloat32,
                                               SAMPLE_RATE,
                                               FRAMES_PER_BUFFER,
                                               audioCallback,
                                               this); // Pass 'this' as userData
    if (errorStream != paNoError) {
        std::cerr << "PortAudio error in Pa_OpenDefaultStream(): "
                  << Pa_GetErrorText(errorStream) << std::endl;
        return;
    }

    errorStream = Pa_StartStream(stream);
    if (errorStream != paNoError) {
        std::cerr << "PortAudio error in Pa_StartStream(): "
                  << Pa_GetErrorText(errorStream) << std::endl;
    }
}

void AudioGenerator::noteOn(int noteNumber) {
    std::lock_guard<std::mutex> lock(paramsMutex);
    params.currentNote = noteNumber;
    params.noteOn = true;
    params.noteTriggeredTime = currentTimeInSeconds;

    // Compute frequency from MIDI note number
    float freq = 220.0f * std::pow(2.0f, noteNumber / 12.0f);

    // Set oscillator frequencies
    oscillator1->setFrequency(freq + params.osc1FreqOffset);
    oscillator2->setFrequency(freq);

    // Trigger the envelope
    envelope->noteOn(currentTimeInSeconds);
}

void AudioGenerator::noteOff() {
    std::lock_guard<std::mutex> lock(paramsMutex);
    params.noteOn = false;
    params.noteReleasedTime = currentTimeInSeconds;

    // Release the envelope
    envelope->noteOff(currentTimeInSeconds);
}

SynthParameters AudioGenerator::getParams() {
    std::lock_guard<std::mutex> lock(paramsMutex);
    return params;
}

void AudioGenerator::setParams(const SynthParameters& newParams) {
    std::lock_guard<std::mutex> lock(paramsMutex);

    // Update parameters

    // Oscillators
    if (params.osc1Waveform != newParams.osc1Waveform) {
        params.osc1Waveform = newParams.osc1Waveform;
        oscillator1->setWaveform(static_cast<Oscillator::WaveformType>(params.osc1Waveform));
    }

    if (params.osc1FreqOffset != newParams.osc1FreqOffset) {
        params.osc1FreqOffset = newParams.osc1FreqOffset;
        // Recalculate frequency if a note is active
        if (params.currentNote >= 0) {
            float baseFreq = 220.0f * std::pow(2.0f, params.currentNote / 12.0f);
            oscillator1->setFrequency(baseFreq + params.osc1FreqOffset);
        }
    }

    params.osc1Enabled = newParams.osc1Enabled;
    params.osc2Enabled = newParams.osc2Enabled;

    // Envelope
    if (params.attackTime != newParams.attackTime) {
        params.attackTime = newParams.attackTime;
        envelope->setAttackTime(params.attackTime);
    }

    if (params.releaseTime != newParams.releaseTime) {
        params.releaseTime = newParams.releaseTime;
        envelope->setReleaseTime(params.releaseTime);
    }

    // Filter
    if (params.filterCutoff != newParams.filterCutoff) {
        params.filterCutoff = newParams.filterCutoff;
        filter->setCutoff(params.filterCutoff);
    }

    if (params.filterResonance != newParams.filterResonance) {
        params.filterResonance = newParams.filterResonance;
        filter->setResonance(params.filterResonance);
    }

    // Delay
    if (params.delayTime != newParams.delayTime) {
        params.delayTime = newParams.delayTime;
        delay->setDelayTime(params.delayTime);
    }

    if (params.delayMix != newParams.delayMix) {
        params.delayMix = newParams.delayMix;
        delay->setMix(params.delayMix);
    }
}

int AudioGenerator::audioCallback(const void *inputBuffer, void *outputBuffer,
                                  unsigned long framesPerBuffer,
                                  const PaStreamCallbackTimeInfo *timeInfo,
                                  PaStreamCallbackFlags statusFlags,
                                  void *userData) {
    // Retrieve AudioGenerator instance
    AudioGenerator* generator = static_cast<AudioGenerator*>(userData);
    float* out = static_cast<float*>(outputBuffer);

    // Increment current time
    generator->currentTimeInSeconds += framesPerBuffer / (double)SAMPLE_RATE;

    // Process audio buffer
    generator->processAudio(out, framesPerBuffer);

    return paContinue;
}

void AudioGenerator::processAudio(float* outputBuffer, unsigned long framesPerBuffer) {
    // Copy parameters (thread-safe)
    SynthParameters localParams;
    {
        std::lock_guard<std::mutex> lock(paramsMutex);
        localParams = params;
    }

    // Clear the output buffer
    std::fill(outputBuffer, outputBuffer + framesPerBuffer * 2, 0.0f);

    // Temporary stereo buffer
    float tempBuffer[FRAMES_PER_BUFFER * 2] = {0};

    // Oscillators (if enabled)
    if (localParams.osc1Enabled) {
        oscillator1->setWaveform(static_cast<Oscillator::WaveformType>(localParams.osc1Waveform));
        oscillator1->fillBuffer(tempBuffer, framesPerBuffer, 2);
    }

    if (localParams.osc2Enabled) {
        oscillator2->fillBuffer(tempBuffer, framesPerBuffer, 2);
    }

    // Apply envelope
    envelope->process(tempBuffer, framesPerBuffer, 2, currentTimeInSeconds);

    // Apply filter
    filter->process(tempBuffer, framesPerBuffer, 2);

    // Apply delay effect
    delay->process(tempBuffer, framesPerBuffer, 2);

    // Copy result to output buffer
    std::copy(tempBuffer, tempBuffer + framesPerBuffer * 2, outputBuffer);
}
