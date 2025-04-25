// src/ui/MainWindow.cpp
#include "ui/MainWindow.h"
#include "audio/AudioGenerator.h"

#include <iostream>
#include <thread>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_render.h>

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

constexpr float FRAMERATE = 60.0f;
constexpr std::chrono::duration<double, std::milli> TARGET_FRAMETIME(1000.0 / FRAMERATE);

MainWindow::MainWindow() : audioGenerator(nullptr) {
    // Initialisation by default
}

MainWindow::~MainWindow() {
    //Cleanup already done in run()
}

void MainWindow::init() {
    // Setup SDL
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        SDL_Log("Error: SDL_Init(): %s\n", SDL_GetError());
        return;
    }
    // Create window with SDL_Renderer graphics context
    Uint32 window_flags = SDL_WINDOW_HIDDEN;
    window = SDL_CreateWindow("Synthesizer", 800, 600, window_flags);
    if (nullptr == window) {
        SDL_Log("Error: SDL_CreateWindow(): %s\n", SDL_GetError());
        return;
    }
    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
    if (nullptr == renderer) {
        SDL_Log("Error: SDL_CreateRenderer(): %s\n", SDL_GetError());
        return;
    }
    SDL_SetWindowPosition(
            window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(window);

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    // Setup DearImGui style
    ImGui::StyleColorsDark();
    ImGui::GetStyle().WindowRounding = 0.0f;

    // Setup Platform/Renderer backends
    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);
}

void MainWindow::run() {
    const auto clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    bool done { false };
    while (!done){
        auto frameStart = std::chrono::high_resolution_clock::now();

        SDL_Event event;
        while (SDL_PollEvent(&event)){
            ImGui_ImplSDL3_ProcessEvent(&event);

            // Only process close events
            if (SDL_EVENT_QUIT == event.type)
                done = true;
            if ((SDL_EVENT_WINDOW_CLOSE_REQUESTED == event.type)
                && (SDL_GetWindowID(window) == event.window.windowID))
                done = true;
        }

        // Start the Dear ImGui frame
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        // User interface and keyboard management
        draw();

        // Rendering
        ImGui::Render();
        SDL_SetRenderDrawColorFloat(renderer,
                                  clear_color.x, clear_color.y, clear_color.z, clear_color.w);
        SDL_RenderClear(renderer);
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);

        // Calculate time spent and sleep if needed
        auto frameEnd = std::chrono::high_resolution_clock::now();
        auto frameDuration = frameEnd - frameStart;
        if (frameDuration < TARGET_FRAMETIME) {
            std::this_thread::sleep_for(TARGET_FRAMETIME - frameDuration);
        }
    }

    // Cleanup
    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void MainWindow::draw() {
    // Check if the audio generator is available
    if (!audioGenerator) {
        // Simple interface without audio
        ImGui::Begin("My Window");
        ImGui::Text("Audio generator not available");
        if (ImGui::Button("Click here")) {
            std::cout << "Button clicked!" << std::endl;
        }
        ImGui::End();
        return;
    }

    // User interface variables
    params = audioGenerator->getParams();
    bool paramsChanged = false;

    // Get keyboard state
    int numKeys = 0;
    const bool* keyboardState = SDL_GetKeyboardState(&numKeys);

    // Keyboard input handling (simplified version)
    if (keyboardState) {
        const SDL_Scancode keyScancodes[] = {
            SDL_SCANCODE_A, SDL_SCANCODE_W, SDL_SCANCODE_S,
            SDL_SCANCODE_E, SDL_SCANCODE_D, SDL_SCANCODE_F,
            SDL_SCANCODE_T, SDL_SCANCODE_G, SDL_SCANCODE_Y,
            SDL_SCANCODE_H, SDL_SCANCODE_U, SDL_SCANCODE_J,
            SDL_SCANCODE_K
        };

        bool anyKeyPressed = false;
        int pressedNoteIndex = -1;

        // Check if a key is pressed
        for (int i = 0; i < 13; i++) {
            if (keyScancodes[i] < numKeys && keyboardState[keyScancodes[i]]) {
                anyKeyPressed = true;
                pressedNoteIndex = i;
                break; // Use the first detected key
            }
        }

        if (anyKeyPressed) {
            // If a new key is pressed, different from the current one
            if (currentKey != pressedNoteIndex || keySource != KeySource::PHYSICAL) {
                if (currentKey != -1) {
                    // Release the current note before playing the new one
                    audioGenerator->noteOff();
                }
                audioGenerator->noteOn(pressedNoteIndex);
                currentKey = pressedNoteIndex;
                keySource = KeySource::PHYSICAL;
            }
        } else if (keySource == KeySource::PHYSICAL && currentKey != -1) {
            // If no key is pressed and the last note was played by the keyboard
            audioGenerator->noteOff();
            currentKey = -1;
        }
    }

    // Synthesizer user interface
    ImGui::Begin("Synthesizer Controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    // User instructions
    ImGui::TextColored(ImVec4(0.0f, 0.8f, 0.8f, 1.0f), "Keyboard Controls: Q,Z,S,E,D,F,T,G,Y,H,U,J,K");

    ImGui::Separator();

    // Oscillators
    ImGui::Text("Oscillators");
    ImGui::Separator();

    if (ImGui::Checkbox("OSC1", &params.osc1Enabled)) {
        paramsChanged = true;
    }
    ImGui::SameLine();

    // Dropdown for OSC1 waveform
    const char* waveforms[] = { "Sine", "Square", "Saw" };
    if (ImGui::Combo("OSC1 Waveform", &params.osc1Waveform, waveforms, IM_ARRAYSIZE(waveforms))) {
        paramsChanged = true;
    }

    // OSC1 frequency offset
    if (ImGui::SliderFloat("OSC1 Frequency Offset", &params.osc1FreqOffset, -5.0f, 5.0f, "%.1f Hz")) {
        paramsChanged = true;
    }

    // OSC2
    if (ImGui::Checkbox("OSC2", &params.osc2Enabled)) {
        paramsChanged = true;
    }
    ImGui::SameLine();
    ImGui::Text("OSC2 (Saw wave)");

    ImGui::Spacing();

    // Envelope
    ImGui::Text("Envelope");
    ImGui::Separator();

    if (ImGui::SliderFloat("Attack", &params.attackTime, 0.0f, 1.0f, "%.2f s")) {
        paramsChanged = true;
    }

    if (ImGui::SliderFloat("Release", &params.releaseTime, 0.0f, 2.0f, "%.2f s")) {
        paramsChanged = true;
    }

    ImGui::Spacing();

    // Filter
    ImGui::Text("Filter");
    ImGui::Separator();

    if (ImGui::SliderFloat("Filter Cutoff", &params.filterCutoff, 20.0f, 20000.0f, "%.0f Hz", ImGuiSliderFlags_Logarithmic)) {
        paramsChanged = true;
    }

    if (ImGui::SliderFloat("Filter Resonance", &params.filterResonance, 0.0f, 1.0f, "%.2f")) {
        paramsChanged = true;
    }

    ImGui::Spacing();

    // Delay
    ImGui::Text("Delay");
    ImGui::Separator();

    if (ImGui::SliderFloat("Delay Time", &params.delayTime, 0.1f, 2.0f, "%.2f s")) {
        paramsChanged = true;
    }

    if (ImGui::SliderFloat("Delay Mix", &params.delayMix, 0.0f, 1.0f, "%.2f")) {
        paramsChanged = true;
    }

    ImGui::Spacing();

    // Virtual Keyboard
    ImGui::Text("Virtual Keyboard");
    ImGui::Separator();

    // Display the keyboard keys
    ImGui::BeginGroup();
    for (int i = 0; i < 13; i++) {
        // Create a button for each note
        char noteLabel[4];
        snprintf(noteLabel, sizeof(noteLabel), "%d", i + 1);

        if (i > 0) ImGui::SameLine();

        // Track if we changed the style for this key
        bool styleChanged = false;

        // Style for pressed keys - from any source (physical or virtual)
        if (i == currentKey) {
            ImGui::PushStyleColor(ImGuiCol_Button, (ImVec4)ImColor::HSV(0.3f, 0.8f, 0.8f));
            styleChanged = true;
        }

        // Check if the key is being held down
        bool held = ImGui::Button(noteLabel, ImVec2(30, 60));
        bool hovered = ImGui::IsItemHovered();
        bool active = ImGui::IsItemActive();

        // If the button is being held (clicked and held)
        if (active && hovered) {
            // Trigger the note if it is not already playing
            if (currentKey != i || keySource != KeySource::VIRTUAL) {
                audioGenerator->noteOn(i);
                currentKey = i;
                keySource = KeySource::VIRTUAL;
            }
        }
        // If the button was just released and it was our virtual note
        else if (!active && currentKey == i && keySource == KeySource::VIRTUAL) {
            // Release the note
            audioGenerator->noteOff();
            currentKey = -1;
        }

        // Restore the style only if we changed it
        if (styleChanged) {
            ImGui::PopStyleColor();
        }
    }
    ImGui::EndGroup();
    ImGui::End();

    // Apply parameter changes
    if (paramsChanged) {
        audioGenerator->setParams(params);
    }
}
