//
// Created by bobyl on 25-04-25.
//

#ifndef AUDIO_BUFFER_H
#define AUDIO_BUFFER_H

struct AudioBuffer {
    float* data;     // Pointer to audio data
    int size;        // Number of samples (frames)
    int stride;

    // Constructor
    AudioBuffer(float* data, int size, int stride = 2) : data(data), size(size), stride(stride) {}
};

#endif // AUDIO_BUFFER_H
