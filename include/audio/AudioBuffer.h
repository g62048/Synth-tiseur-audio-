//
// Created by bobyl on 25-04-25.
//

#ifndef AUDIO_BUFFER_H
#define AUDIO_BUFFER_H

struct AudioBuffer {
    float* data;     // Pointeur vers les données audio
    int size;        // Nombre d'échantillons (frames)
    int stride;      // Pas entre deux échantillons du même canal (2 pour stéréo entrelacé)

    // Constructeur
    AudioBuffer(float* data, int size, int stride = 2) : data(data), size(size), stride(stride) {}
};

#endif // AUDIO_BUFFER_H
