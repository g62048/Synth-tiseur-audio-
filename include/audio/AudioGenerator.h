#ifndef AUDIO_GENERATOR_H
#define AUDIO_GENERATOR_H

#include <portaudio.h>
#include <mutex>
#include <memory>

#include "AudioBuffer.h"
#include "SynthParameters.h"

// Forward declarations
class Oscillator;
class Envelope;
class Filter;
class Delay;

class AudioGenerator {
public:
    // Audio constants
    static constexpr int SAMPLE_RATE = 44100;
    static constexpr int FRAMES_PER_BUFFER = 256;

    AudioGenerator();
    ~AudioGenerator();

    void init();

    // Methods to control notes
    void noteOn(int noteNumber);
    void noteOff();

    // Thread-safe accessors for parameters
    SynthParameters getParams();
    void setParams(const SynthParameters& params);

private:
    PaStream* stream;

    // Audio modules
    std::unique_ptr<Oscillator> oscillator1;
    std::unique_ptr<Oscillator> oscillator2;
    std::unique_ptr<Envelope> envelope;
    std::unique_ptr<Filter> filter;
    std::unique_ptr<Delay> delay;

    // Shared synthesizer parameters (thread-safe)
    SynthParameters params;
    std::mutex paramsMutex;

    // Current time in seconds
    double currentTimeInSeconds = 0.0;

    // PortAudio callback
    static int audioCallback(
        const void* inputBuffer,
        void* outputBuffer,
        unsigned long framesPerBuffer,
        const PaStreamCallbackTimeInfo* timeInfo,
        PaStreamCallbackFlags statusFlags,
        void* userData
    );

    // Method called by the callback to process audio
    void processAudio(float* outputBuffer, unsigned long framesPerBuffer);
};

#endif // AUDIO_GENERATOR_H
