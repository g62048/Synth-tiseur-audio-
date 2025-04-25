
#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <SDL3/SDL.h>
#include "audio/SynthParameters.h"

class AudioGenerator;

class MainWindow {
public:
    MainWindow();
    ~MainWindow();

    void init();
    void run();

    // Method to set the audio generator
    void setAudioGenerator(AudioGenerator* generator) { audioGenerator = generator; }

private:
    SDL_Window* window = nullptr;
    SDL_Renderer* renderer = nullptr;

    AudioGenerator* audioGenerator = nullptr;
    SynthParameters params;

    int currentKey = -1; // Currently played note (-1 = none)
    bool keyStates[128] = { false }; // To track the state of the keys

    void draw();
    enum class KeySource {
        PHYSICAL,  // Note triggered by a physical key
        VIRTUAL    // Note triggered by a click on the virtual keyboard
    };
    KeySource keySource = KeySource::PHYSICAL;
};

#endif // MAIN_WINDOW_H
