//
// Created by bobyl on 31-03-25.
//
#include "audio/Delay.h"
#include <algorithm>

Delay::Delay(int sampleRate) : sampleRate(sampleRate) {
    // Initialization with default values
    delayTime = 0.3f;
    mix = 0.3f;

    resizeBuffer();
}

void Delay::setDelayTime(float delayTimeInSeconds) {
    // Limit between 0.1s and 2s as specified
    delayTime = std::max(0.1f, std::min(2.0f, delayTimeInSeconds));
    resizeBuffer();
}

void Delay::setMix(float mixValue) {
    // Limit between 1 and 2
    mix = std::max(0.0f, std::min(1.0f, mixValue));
}

void Delay::resizeBuffer() {
    // Calculate the buffer size based on the delay
    int newBufferSize = (int)(delayTime * sampleRate) * 2; //* 2 for stereo


    if (bufferSize == newBufferSize) {
        return;
    }

    // Resize the buffer and fill it with zeros
    delayBuffer.resize(newBufferSize, 0.0f);
    bufferSize = newBufferSize;

    readIndex = 0;
    writeIndex = bufferSize / 2; // Start in the middle for maximum delay
}

void Delay::process(float* buffer, int numFrames, int stride) {
    for (int i = 0; i < numFrames; i++) {
        // For each sample (left and right)
        for (int channel = 0; channel < 2; channel++) {
            int index = i * stride + channel;

            // Read the delayed value
            float delayedSample = delayBuffer[readIndex + channel];

            // Mix the original signal with the delayed signal
            float originalSample = buffer[index];
            buffer[index] = originalSample + mix * delayedSample;

            // Write the new sample to the delay buffer
            delayBuffer[writeIndex + channel] = buffer[index];
        }

        // Advance the indices taking into account the size of the buffer
        readIndex = (readIndex + 2) % bufferSize;
        writeIndex = (writeIndex + 2) % bufferSize;
    }
}