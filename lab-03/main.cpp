#include "AppManager.h"
#include <iostream>
#include <cstdlib>
#include <csignal>

AppManager* globalApp = nullptr;

void signalHandler(int) {
    if (globalApp) {
        ConsoleUtils::showCursor();
        ConsoleUtils::clearScreen();
    }
    std::exit(0);
}

int main(int argc, char* argv[]) {
    try {
        std::signal(SIGINT, signalHandler);
        std::signal(SIGTERM, signalHandler);
        
        AppManager app;
        globalApp = &app;
        app.run(argc, argv);
        
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        ConsoleUtils::showCursor();
        return 1;
    } catch (...) {
        std::cerr << "Неизвестная ошибка!" << std::endl;
        ConsoleUtils::showCursor();
        return 1;
    }
    
    ConsoleUtils::showCursor();
    return 0;
}
