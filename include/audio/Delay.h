//
// Created by bobyl on 31-03-25.
//

#ifndef DELAY_H
#define DELAY_H

#include <vector>

#include "AudioBuffer.h"

class Delay {
public:
    Delay(int sampleRate = 44100);

    void setDelayTime(float delayTimeInSeconds);
    void setMix(float mix);

    // Applies the delay effect to the audio buffer
    void process(AudioBuffer& buffer);

private:
    int sampleRate;
    std::vector<float> delayBuffer;
    int bufferSize;
    int readIndex = 0;
    int writeIndex = 0;
    float delayTime = 0.3f; // seconds
    float mix = 0.3f; // 0 à 1

    // Calculate the required buffer size
    void resizeBuffer();
};

#endif // DELAY_H
