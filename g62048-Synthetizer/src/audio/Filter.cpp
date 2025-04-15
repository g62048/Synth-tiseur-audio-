//
// Created by bobyl on 30-03-25.
//
// src/audio/Filter.cpp
#include "audio/Filter.h"
#include <cmath>

Filter::Filter(int sampleRate) : sampleRate(sampleRate) {
    // Initialization
    setCutoff(5000.0f);
    setResonance(0.5f);

    leftState = FilterState();
    rightState = FilterState();

    calculateCoefficients();
}
void Filter::setCutoff(float cutoffFreq) {
    // Limit the cutoff frequency between 20Hz and 20kHz
    cutoff = std::max(20.0f, std::min(20000.0f, cutoffFreq));
    calculateCoefficients();
}

void Filter::setResonance(float res) {
    // Limit resonance between 0 and 1
    resonance = std::max(0.0f, std::min(1.0f, res));
    calculateCoefficients();
}

void Filter::calculateCoefficients() {
    float q = 0.5f / (1.0f - resonance);
    float omega = 2.0f * M_PI * cutoff / sampleRate;
    float alpha = std::sin(omega) / (2.0f * q);
    float cosw = std::cos(omega);

    float norm = 1.0f / (1.0f + alpha);
    a0 = (1.0f - cosw) * 0.5f * norm;
    a1 = (1.0f - cosw) * norm;
    a2 = (1.0f - cosw) * 0.5f * norm;
    b1 = -2.0f * cosw * norm;
    b2 = (1.0f - alpha) * norm;
}

float Filter::processOneSample(float input, FilterState& state) {
    // Implement the filter algorithm
    float output = a0 * input + a1 * state.x1 + a2 * state.x2 - b1 * state.y1 - b2 * state.y2;

    // Update the filter state
    state.x2 = state.x1;
    state.x1 = input;
    state.y2 = state.y1;
    state.y1 = output;

    return output;
}

void Filter::process(float* buffer, int numFrames, int stride) {
    for (int i = 0; i < numFrames; i++) {
        // Treat left and right channels separately
        buffer[i * stride] = processOneSample(buffer[i * stride], leftState);
        buffer[i * stride + 1] = processOneSample(buffer[i * stride + 1], rightState);
    }
}