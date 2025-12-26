#pragma once
#include "Symbol.h"
#include <vector>
#include <thread>
#include <chrono>

class Line {
    std::vector<Symbol> symbols;  // Хранит все символы змейки
    int length;                   // Максимальная длина змейки
    int speed;                    // Скорость движения (символов в секунду)
    bool epilepsy;                // Режим эпилепсии (вкл/выкл)
    int amplitude;                // Размах зигзага (расстояние между левой и правой стороной)
    int startX, startY;           // Начальная позиция змейки
    int currentLength;            // Текущее количество символов в змейке
    bool active;                  // Активна ли змейка
    int direction;                // Текущее направление зигзага (1 - вправо, -1 - влево)

public:
    Line(int startX, int startY, int len, int spd, bool epi);
    bool move();
    bool isActive() const { return active; }
};
