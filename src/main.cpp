
#include "ui/MainWindow.h"
#include "audio/AudioGenerator.h"
int main(int argc, char* argv[]) {
    // Initialize the audio generator
    AudioGenerator audioGenerator;
    audioGenerator.init();

    // Initialize and launch the graphical interface
    MainWindow window;
    window.setAudioGenerator(&audioGenerator); // Connect the audio generator to the interface
    window.init();
    window.run();

    return 0;
}