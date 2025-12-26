#pragma once
#include <iostream>
#include <cstdlib>
#include "ConsoleUtils.h"

class Symbol {
    char ch;
    int x, y;
    int color;

public:
    // Конструктор по умолчанию
    Symbol() : ch(' '), x(0), y(0), color(0) {}
    
    // Основной конструктор
    Symbol(char c, int x, int y, bool epilepsy);
    
    void draw() const;
    void erase() const;
    void moveUp();
    
    int getX() const { return x; }
    int getY() const { return y; }
    char getChar() const { return ch; }
    int getColor() const { return color; }
    
    void setX(int newX) { x = newX; }
    void setY(int newY) { y = newY; }
    void setChar(char c) { ch = c; }
    void setColor(int c) { color = c; }
};
