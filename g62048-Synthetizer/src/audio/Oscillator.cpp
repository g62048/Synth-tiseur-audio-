//
// Created by bobyl on 30-03-25.
//
#include "audio/Oscillator.h"
#include "audio/AudioGenerator.h"
#include <cmath>

Oscillator::Oscillator() {
    // Initialisation values by default
    frequency = 440.0f;
    waveform = SINE;
    phase = 0.0;
}

void Oscillator::setFrequency(float freq) {
    frequency = freq;
}

void Oscillator::setWaveform(WaveformType type) {
    waveform = type;
}

float Oscillator::generate() {
    float sample = 0.0f;

    // generate waveform selectioned
    switch (waveform) {
        case SINE:
            sample = generateSine();
        break;
        case SQUARE:
            sample = generateSquare();
        break;
        case SAW:
            sample = generateSaw();
        break;
    }


    double phaseIncrement = 2.0 * M_PI * frequency / AudioGenerator::SAMPLE_RATE;
    phase += phaseIncrement;
    if (phase > 2.0 * M_PI)
        phase -= 2.0 * M_PI;

    return sample;
}

float Oscillator::generateSine() {
    return 0.5f * std::sin(phase);
}

float Oscillator::generateSquare() {
    return (std::sin(phase) > 0) ? 0.5f : -0.5f;
}

float Oscillator::generateSaw() {
    // Generate saw between -0.5 et 0.5
    return (float)(0.5f * (phase / M_PI - 1.0));
}

void Oscillator::fillBuffer(float* buffer, int numFrames, int stride) {
    for (int i = 0; i < numFrames; i++) {
        float sample = generate();
        // Writing to left and right channels (interlaced format)
        buffer[i * stride] += sample;
        buffer[i * stride + 1] += sample;
    }
}