//
// Created by bobyl on 30-03-25.
//
// src/audio/Envelope.cpp
#include "audio/Envelope.h"
#include <algorithm>

Envelope::Envelope(int sampleRate) : sampleRate(sampleRate) {
    // Initialize default values
    attackTime = 0.1f;
    releaseTime = 0.5f;
    state = IDLE;
    currentValue = 0.0f;
}

void Envelope::setAttackTime(float seconds) {
    attackTime = seconds;
}

void Envelope::setReleaseTime(float seconds) {
    releaseTime = seconds;
}

void Envelope::noteOn(double timeInSeconds) {
    state = ATTACK;
    noteOnTime = timeInSeconds;
}

void Envelope::noteOff(double timeInSeconds) {
    if (state == ATTACK) {
        state = RELEASE;
        noteOffTime = timeInSeconds;
        currentValue = getValue(timeInSeconds);
    }
}

float Envelope::getValue(double timeInSeconds) {
    float value = 0.0f;

    switch (state) {
        case IDLE:
            value = 0.0f;
            break;

        case ATTACK: {
            double timeSinceNoteOn = timeInSeconds - noteOnTime;
            // Linear increase over the attack duration
            if (attackTime > 0.0f) {
                value = std::min(1.0f, (float)(timeSinceNoteOn / attackTime));
            } else {
                value = 1.0f; // Instant attack
            }
            break;
        }

        case RELEASE: {
            double timeSinceNoteOff = timeInSeconds - noteOffTime;
            // Linear decrease over the attack duration
            if (releaseTime > 0.0f) {
                value = std::max(0.0f, currentValue * (1.0f - (float)(timeSinceNoteOff / releaseTime)));
            } else {
                value = 0.0f; // Instant release
            }

            //return to the IDLE state
            if (value <= 0.0f) {
                state = IDLE;
                value = 0.0f;
            }
            break;
        }
    }

    return value;
}

void Envelope::process(AudioBuffer& buffer, double currentTime) {
    for (int i = 0; i < buffer.size; i++) {
        double sampleTime = currentTime + i / (double)sampleRate;
        float envelopeValue = getValue(sampleTime);

        // Application of  envelope to 2 canals (left and right)
        buffer.data[i * buffer.stride] *= envelopeValue;
        buffer.data[i * buffer.stride + 1] *= envelopeValue;
    }
}
