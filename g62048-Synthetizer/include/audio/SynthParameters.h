//
// Created by bobyl on 21-04-25.
//

#ifndef SYNTHPARAMETERS_H
#define SYNTHPARAMETERS_H
struct SynthParameters {
    // Oscillators
    bool osc1Enabled = true;
    bool osc2Enabled = true;
    int osc1Waveform = 0;        // 0: Sine, 1: Square, 2: Saw
    float osc1FreqOffset = 0.0f; // Frequency offset in Hz [-5Hz, 5Hz]

    // Envelope
    float attackTime = 0.1f;     // Attack duration [0s, 1s]
    float releaseTime = 0.5f;    // Release duration [0s, 2s]

    // Filter
    float filterCutoff = 5000.0f;     // Cutoff frequency [20Hz, 20000Hz]
    float filterResonance = 0.5f;     // Resonance [0, 1]

    // Delay
    float delayTime = 0.3f;      // Delay duration [0.1s, 2s]
    float delayMix = 0.3f;       // Mix level [0, 1]

    // Current note state
    int currentNote = -1;             // -1 = no note being played
    bool noteOn = false;
    double noteTriggeredTime = 0.0;
    double noteReleasedTime = 0.0;
};

#endif //SYNTHPARAMETERS_H
