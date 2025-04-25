//
// Created by bobyl on 30-03-25.
//
#ifndef OSCILLATOR_H
#define OSCILLATOR_H
#include "audio/AudioBuffer.h"

class Oscillator {
public:
    enum WaveformType {
        SINE = 0,
        SQUARE = 1,
        SAW = 2
    };

    Oscillator();

    // generate a sample audio with the actual phase
    float generate();

    // Configure the oscillator
    void setFrequency(float freq);
    void setWaveform(WaveformType type);

    void fillBuffer(AudioBuffer& buffer);

private:
    float frequency = 440.0f;
    WaveformType waveform = SINE;
    double phase = 0.0;

    float generateSine();
    float generateSquare();
    float generateSaw();
};

#endif // OSCILLATOR_H
