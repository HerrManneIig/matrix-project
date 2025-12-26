#include "AppManager.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <thread>
#include <chrono>
#include <vector>
#include <random>
#include <algorithm>
#include <cctype>
#include <memory>

void AppManager::printHelp() {
    std::cout << "Использование:\n";
    std::cout << "./matrix [частота 1-30] [скорость 1-30] [длина 1-30] ";
    std::cout << "[вероятность 1-1000] [мин_радиус 1-10] [макс_радиус 1-10] [Y/N]\n";
    std::cout << "Пример: ./matrix 5 15 10 100 2 5 Y\n";
    std::cout << "--help или /? для справки.\n";
}

bool AppManager::validate(int freq, int spd, int len, int expProb, 
                         int minExpRad, int maxExpRad, char epi) {
    return (freq >= 1 && freq <= 30) &&
           (spd >= 1 && spd <= 30) &&
           (len >= 1 && len <= 30) &&
           (expProb >= 1 && expProb <= 1000) &&
           (minExpRad >= 1 && minExpRad <= 10) &&
           (maxExpRad >= 1 && maxExpRad <= 10) &&
           (minExpRad <= maxExpRad) &&
           (epi == 'Y' || epi == 'N');
}

void AppManager::inputDialog() {
    // Ввод частоты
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

    // Ввод скорости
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

    // Ввод длины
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

    // Ввод вероятности взрыва
    while (true) {
        std::cout << "Введите вероятность взрыва (1-1000): ";
        std::cin >> explosionProbability;
        if (std::cin.fail() || explosionProbability < 1 || explosionProbability > 1000) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Введите число от 1 до 1000.\n";
            continue;
        }
        break;
    }

    // Ввод минимального радиуса взрыва
    while (true) {
        std::cout << "Введите минимальный радиус взрыва (1-10): ";
        std::cin >> minExplosionRadius;
        if (std::cin.fail() || minExplosionRadius < 1 || minExplosionRadius > 10) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Введите число от 1 до 10.\n";
            continue;
        }
        break;
    }

    // Ввод максимального радиуса взрыва
    while (true) {
        std::cout << "Введите максимальный радиус взрыва (1-10): ";
        std::cin >> maxExplosionRadius;
        if (std::cin.fail() || maxExplosionRadius < 1 || maxExplosionRadius > 10) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка! Введите число от 1 до 10.\n";
            continue;
        }
        if (maxExplosionRadius < minExplosionRadius) {
            std::cout << "Ошибка! Максимальный радиус не может быть меньше минимального.\n";
            continue;
        }
        break;
    }

    char epi;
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
    if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "/?")) {
        printHelp();
        exit(0);
    }

    if (argc == 8) {
        try {
            int f = std::stoi(argv[1]);
            int s = std::stoi(argv[2]);
            int l = std::stoi(argv[3]);
            int exp = std::stoi(argv[4]);
            int minR = std::stoi(argv[5]);
            int maxR = std::stoi(argv[6]);
            char epi = toupper(argv[7][0]);
            
            if (!validate(f, s, l, exp, minR, maxR, epi)) {
                std::cout << "Ошибка параметров! Используйте ./matrix --help\n";
                exit(1);
            }
            frequency = f;
            speed = s;
            length = l;
            explosionProbability = exp;
            minExplosionRadius = minR;
            maxExplosionRadius = maxR;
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

std::vector<int> AppManager::generateIntervals(int frequency) {
    std::vector<int> intervals;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 1000);
    
    for (int i = 0; i < frequency; i++) {
        intervals.push_back(dis(gen));
    }
    
    std::sort(intervals.begin(), intervals.end());
    return intervals;
}

void AppManager::createNewLine(int width, int height) {
    int startX = 1 + rand() % width;
    lines.push_back(std::unique_ptr<Line>(
        new Line(startX, height, length, speed, epilepsy,
                explosionProbability, minExplosionRadius, maxExplosionRadius)
    ));
}

void AppManager::updateLines() {
    for (auto& line : lines) {
        if (line->isActive()) {
            line->move();
        }
    }
}

void AppManager::updateExplosions() {
    for (auto& explosion : explosions) {
        if (explosion->isActive()) {
            explosion->move();
        }
    }
}

void AppManager::checkForExplosions() {
    for (auto& line : lines) {
        if (line->isActive() && line->checkExplosion()) {
            // Создаем взрыв в позиции головы линии
            int headX = line->getHeadX();
            int headY = line->getHeadY();
            
            explosions.push_back(std::unique_ptr<Explosion>(
                new Explosion(headX, headY, 
                            line->getMinExplosionRadius(),
                            line->getMaxExplosionRadius())
            ));
            
            // Уменьшаем длину линии на 1
            line->explode();
        }
    }
}

void AppManager::removeInactiveFigures() {
    // Удаляем неактивные линии
    for (auto it = lines.begin(); it != lines.end(); ) {
        if (!(*it)->isActive()) {
            it = lines.erase(it);
        } else {
            ++it;
        }
    }
    
    // Удаляем неактивные взрывы
    for (auto it = explosions.begin(); it != explosions.end(); ) {
        if (!(*it)->isActive()) {
            it = explosions.erase(it);
        } else {
            ++it;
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
    
    std::vector<int> intervals = generateIntervals(frequency);
    size_t currentIntervalIndex = 0;
    auto startTime = std::chrono::steady_clock::now();
    
    while (true) {
        auto currentTime = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - startTime).count();
        
        // Создание новых линий по расписанию
        if (currentIntervalIndex < intervals.size() && elapsed >= intervals[currentIntervalIndex]) {
            createNewLine(width, height);
            currentIntervalIndex++;
        }
        
        // Обновление состояния
        updateLines();
        updateExplosions();
        
        // Проверка на взрывы
        checkForExplosions();
        
        // Удаление неактивных фигур
        removeInactiveFigures();
        
        // Сброс таймера каждую секунду
        if (elapsed >= 1000) {
            startTime = currentTime;
            intervals = generateIntervals(frequency);
            currentIntervalIndex = 0;
        }
        
        // Небольшая задержка для снижения нагрузки
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}
