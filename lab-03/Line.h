#pragma once
#include "Figure.h"
#include "Symbol.h"
#include <vector>
#include <memory>

class Line : public Figure {
    std::vector<Symbol> symbols;
    int length;
    int speed;
    bool epilepsy;
    int amplitude;
    int startX, startY;
    int currentLength;
    bool active;
    int direction;
    
    // Параметры взрыва
    int explosionProbability;
    int minExplosionRadius;
    int maxExplosionRadius;
    
public:
    Line(int startX, int startY, int len, int spd, bool epi, 
         int expProb, int minExpRad, int maxExpRad);
    
    // Методы Figure
    void draw() override;
    void erase() override;
    void move() override;
    bool isActive() const override { return active; }
    void setActive(bool a) override { active = a; }
    
    // Взрыв
    bool checkExplosion() const;
    void explode();
    int getHeadX() const;
    int getHeadY() const;
    
    // Геттеры для параметров взрыва
    int getMinExplosionRadius() const { return minExplosionRadius; }
    int getMaxExplosionRadius() const { return maxExplosionRadius; }
    
private:
    void addNewSymbol();
    void removeOldSymbols();
};
