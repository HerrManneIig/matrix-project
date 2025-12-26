#include "AppManager.h"
#include <iostream>
#include <cstdlib>
#include <csignal>

// Глобальная переменная для корректного завершения
AppManager* globalApp = nullptr;

// Обработчик сигналов для корректного завершения
void signalHandler(int signal) {
    if (globalApp) {
        ConsoleUtils::showCursor();
        ConsoleUtils::clearScreen();
    }
    std::exit(0);
}

int main(int argc, char* argv[]) {
    try {
        // Устанавливаем обработчики сигналов
        std::signal(SIGINT, signalHandler);  // Ctrl+C
        std::signal(SIGTERM, signalHandler); // Завершение процесса
        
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
