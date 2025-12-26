#pragma once
#include "Line.h"
#include "Explosion.h"
#include "ConsoleUtils.h"
#include <vector>
#include <memory>
#include <string>

class AppManager {
    int frequency;          // частота генерации линий
    int speed;              // скорость линий
    int length;             // длина линий
    bool epilepsy;          // режим эпилепсии
    
    // Новые параметры
    int explosionProbability;   // вероятность взрыва (1-1000)
    int minExplosionRadius;     // минимальный радиус взрыва (1-10)
    int maxExplosionRadius;     // максимальный радиус взрыва (1-10)
    
    std::vector<std::unique_ptr<Line>> lines;
    std::vector<std::unique_ptr<Explosion>> explosions;
    
public:
    void printHelp();
    bool validate(int freq, int spd, int len, int expProb, int minExpRad, int maxExpRad, char epi);
    void inputDialog();
    void parseCLI(int argc, char* argv[]);
    void run(int argc, char* argv[]);
    
private:
    std::vector<int> generateIntervals(int frequency);
    void createNewLine(int width, int height);
    void updateLines();
    void updateExplosions();
    void checkForExplosions();
    void removeInactiveFigures();
};
