//
// Created by bobyl on 31-03-25.
//

#ifndef FILTER_H
#define FILTER_H
#include "AudioBuffer.h"

class Filter {
public:
    Filter(int sampleRate = 44100);

    // Configure the filter
    void setCutoff(float cutoffFreq);
    void setResonance(float resonance);

    // Applies the filter to the audio buffer
    void process(AudioBuffer& buffer);

private:
    float cutoff = 5000.0f;  // Cutoff frequency in Hz
    float resonance = 0.5f;  // Resonance (0 to 1)
    int sampleRate;

    // Filter coefficients
    float a0 = 0.0f, a1 = 0.0f, a2 = 0.0f;
    float b1 = 0.0f, b2 = 0.0f;

    // Filter state (per channel)
    struct FilterState {
        float x1 = 0.0f, x2 = 0.0f;
        float y1 = 0.0f, y2 = 0.0f;
    };

    FilterState leftState;
    FilterState rightState;

    void calculateCoefficients();

    float processOneSample(float input, FilterState& state);
};

#endif // FILTER_H