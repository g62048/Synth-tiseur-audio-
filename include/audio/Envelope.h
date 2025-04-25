//
// Created by bobyl on 31-03-25.
//

#ifndef ENVELOPE_H
#define ENVELOPE_H
#include "AudioBuffer.h"

class Envelope {
public:
    enum EnvelopeState {
        IDLE,
        ATTACK,
        RELEASE
    };

    Envelope(int sampleRate = 44100);

    // Configure the envelope
    void setAttackTime(float seconds);
    void setReleaseTime(float seconds);

    // Controls the state of the envelope
    void noteOn(double timeInSeconds);
    void noteOff(double timeInSeconds);

    // Calculates the envelope value at the given time
    float getValue(double timeInSeconds);

    // Applies the envelope to the audio buffer
    void process(AudioBuffer& buffer, double currentTime);

private:
    float attackTime = 0.1f; // seconds
    float releaseTime = 0.5f; // seconds
    int sampleRate;

    EnvelopeState state = IDLE;
    double noteOnTime = 0.0;
    double noteOffTime = 0.0;
    float currentValue = 0.0f;
};

#endif // ENVELOPE_H
