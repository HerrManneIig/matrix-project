#pragma once
#include "Line.h"
#include "ConsoleUtils.h"
#include <string>
#include <vector>

class AppManager {
    int frequency;      // частота генерации линий (1-30)
    int speed;          // скорость линий
    int length;         // длина линий
    bool epilepsy;      // режим эпилепсии
    
public:
    void printHelp();                     // вывод справки
    bool validate(int freq, int spd, int len, char epi); // проверка корректности параметров
    void inputDialog();                   // диалоговый режим
    void parseCLI(int argc, char* argv[]);// режим командной строки
    void run(int argc, char* argv[]);     // запуск программы
};
