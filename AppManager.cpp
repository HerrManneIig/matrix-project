#include "AppManager.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <thread>
#include <chrono>
#include <random>
#include <algorithm>
#include <cctype>

void AppManager::printHelp() {
    std::cout << "Использование:\n";
    std::cout << "./matrix [частота 1-30] [скорость 1-30] [длина 1-30] [Y/N]\n";
    std::cout << "Пример: ./matrix 3 15 10 Y\n";
    std::cout << "--help или /? для справки.\n";
}

bool AppManager::validate(int freq, int spd, int len, char epi) {
    return (freq >= 1 && freq <= 30) &&
           (spd >= 1 && spd <= 30) &&
           (len >= 1 && len <= 30) &&
           (epi == 'Y' || epi == 'N');
}

void AppManager::inputDialog() {
    // Ввод частоты с проверкой
    while (true) {
        std::cout << "Введите частоту генерации линий (1-30 линий/сек): ";
        std::cin >> frequency;
        if (std::cin.fail() || frequency < 1 || frequency > 30) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Введите число от 1 до 30.\n";
            continue;
        }
        break;
    }

    // Ввод скорости с проверкой
    while (true) {
        std::cout << "Введите скорость линий (1-30): ";
        std::cin >> speed;
        if (std::cin.fail() || speed < 1 || speed > 30) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Введите число от 1 до 30.\n";
            continue;
        }
        break;
    }

    // Ввод длины с проверкой
    while (true) {
        std::cout << "Введите длину линий (1-30): ";
        std::cin >> length;
        if (std::cin.fail() || length < 1 || length > 30) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Введите число от 1 до 30.\n";
            continue;
        }
        break;
    }

    char epi;
    // Ввод режима эпилепсии с проверкой
    while (true) {
        std::cout << "Включить режим эпилепсии (Y/N): ";
        std::cin >> epi;
        epi = toupper(epi);
        if (epi == 'Y' || epi == 'N') {
            epilepsy = (epi == 'Y');
            break;
        } else {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Введите Y или N.\n";
        }
    }
}

void AppManager::parseCLI(int argc, char* argv[]) {
    // Если передан один аргумент и это справка
    if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "/?")) {
        printHelp();
        exit(0);
    }

    // Если передано четыре аргумента (всего 5 включая имя программы)
    if (argc == 5) {  // Исправлено: было 4, должно быть 5 (частота, скорость, длина, эпилепсия + имя программы)
        try {
            int f = std::stoi(argv[1]);      // Первый аргумент - частота
            int s = std::stoi(argv[2]);      // Второй аргумент - скорость
            int l = std::stoi(argv[3]);      // Третий аргумент - длина
            char epi = toupper(argv[4][0]);  // Четвертый аргумент - режим эпилепсии
            
            if (!validate(f, s, l, epi)) {
                std::cout << "Ошибка параметров! Используйте ./matrix --help\n";
                exit(1);
            }
            frequency = f;
            speed = s;
            length = l;
            epilepsy = (epi == 'Y');
        } catch (const std::exception& e) {
            std::cout << "Ошибка преобразования параметров! Используйте ./matrix --help\n";
            exit(1);
        }
    } else if (argc > 1) {
        std::cout << "Неверное количество аргументов! Используйте ./matrix --help\n";
        exit(1);
    } else {
        inputDialog();
    }
}

void AppManager::generateIntervals() {
    intervals.clear();
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 1000);
    
    for (int i = 0; i < frequency; i++) {
        intervals.add(dis(gen));
    }
    
    // Сортируем интервалы по возрастанию
    // Используем пузырьковую сортировку, так как у нас небольшое количество элементов
    for (int i = 0; i < intervals.size() - 1; i++) {
        for (int j = 0; j < intervals.size() - i - 1; j++) {
            if (intervals[j] > intervals[j + 1]) {
                int temp = intervals[j];
                intervals[j] = intervals[j + 1];
                intervals[j + 1] = temp;
            }
        }
    }
}

void AppManager::run(int argc, char* argv[]) {
    parseCLI(argc, argv);
    srand(time(0));
    ConsoleUtils::clearScreen();
    ConsoleUtils::hideCursor();

    int width = 80;
    int height = 24;
    
    // Генерируем интервалы для линий
    generateIntervals();
    int currentIntervalIndex = 0;
    auto startTime = std::chrono::steady_clock::now();
    
    while (true) {
        auto currentTime = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - startTime).count();
        
        // Проверяем, пора ли создавать новую линию
        if (currentIntervalIndex < intervals.size() && elapsed >= intervals[currentIntervalIndex]) {
            // Случайная позиция по X от 1 до ширины терминала
            int startX = 1 + rand() % width;
            
            // Создаем новую линию с заданными параметрами
            activeLines.add(Line(startX, height, length, speed, epilepsy));
            
            currentIntervalIndex++;
        }
        
        // Двигаем все активные линии и удаляем неактивные
        for (int i = 0; i < activeLines.size(); ) {
            if (!activeLines[i].move()) {
                activeLines.removeAt(i);
            } else {
                i++;
            }
        }
        
        // Если прошла секунда, генерируем новые интервалы для следующей секунды
        if (elapsed >= 1000) {
            startTime = currentTime;
            generateIntervals();
            currentIntervalIndex = 0;
        }
        
        // Небольшая задержка для снижения нагрузки на CPU
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}
