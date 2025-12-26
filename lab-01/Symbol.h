#pragma once
#include <iostream>
#include <cstdlib>
#include "ConsoleUtils.h"

class Symbol {
    char ch;
    int x, y;
    int color;

public:
    Symbol(char c, int x, int y, bool epilepsy);
    void draw() const;
    void erase() const;
    void moveUp();
    
    // Геттеры
    int getX() const { return x; }
    int getY() const { return y; }
    
    // Сеттеры
    void setX(int newX) { x = newX; }
    void setY(int newY) { y = newY; }
};
