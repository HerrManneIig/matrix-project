#pragma once
#include "Symbol.h"
#include <vector>
#include <thread>
#include <chrono>

class Line {
    std::vector<Symbol> symbols;
    int length;
    int speed;
    bool epilepsy;
    int amplitude;
    int startX, startY;
    int currentLength;
    bool active;
    int direction;

public:
    Line(int startX, int startY, int len, int spd, bool epi);
    bool move();
    bool isActive() const { return active; }
};
