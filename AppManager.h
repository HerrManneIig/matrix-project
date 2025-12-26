#pragma once
#include "Line.h"       // для работы с линиями
#include "ConsoleUtils.h"
#include <string>       // для строковых аргументов

class AppManager {
    int speed;          // скорость линий
    int length;         // длина линий
    bool epilepsy;      // режим эпилепсии
public:
    void printHelp();                     // вывод справки
    bool validate(int speed, int length, char epi); // проверка корректности параметров
    void inputDialog();                   // диалоговый режим
    void parseCLI(int argc, char* argv[]);// режим командной строки
    void run(int argc, char* argv[]);     // запуск программы
};
