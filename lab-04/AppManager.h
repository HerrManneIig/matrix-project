#pragma once
#include "Line.h"
#include "LinkedList.h"
#include "ArrayList.h"
#include "ConsoleUtils.h"
#include <string>

class AppManager {
    int frequency;      // частота генерации линий
    int speed;          // скорость линий
    int length;         // длина линий
    bool epilepsy;      // режим эпилепсии
    
    LinkedList<Line> activeLines;  // Используем наш LinkedList
    ArrayList<int> intervals;      // Используем наш ArrayList
    
public:
    void printHelp();
    bool validate(int freq, int spd, int len, char epi);
    void inputDialog();
    void parseCLI(int argc, char* argv[]);
    void run(int argc, char* argv[]);
    
private:
    void generateIntervals();
};
