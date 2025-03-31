
#include "ui/MainWindow.h"
#include "audio/AudioGenerator.h"
int main() {
    MainWindow window;
    AudioGenerator generator;
    generator.init();
    window.init();
    window.run();
    return 0;
}