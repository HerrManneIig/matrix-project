#pragma once
#include "Symbol.h"
#include "LinkedList.h"
#include <thread>
#include <chrono>

class Line {
    LinkedList<Symbol> symbols;  // Используем наш LinkedList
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
