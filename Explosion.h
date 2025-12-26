#pragma once
#include "Figure.h"
#include "Symbol.h"
#include <vector>
#include <memory>
#include <chrono>

class Explosion : public Figure {
    struct ExplosionParticle {
        Symbol symbol;
        int dx; // направление по X (-1, 0, 1)
        int dy; // направление по Y (-1, 0, 1)
        int distance; // текущее расстояние от центра
        int maxDistance; // максимальное расстояние
        
        // Конструктор для инициализации всех полей
        ExplosionParticle(Symbol s, int dX, int dY, int dist, int maxDist)
            : symbol(s), dx(dX), dy(dY), distance(dist), maxDistance(maxDist) {}
    };
    
    std::vector<ExplosionParticle> particles;
    int centerX, centerY;
    int currentRadius;
    int maxRadius;
    bool active;
    std::chrono::steady_clock::time_point lastMoveTime;
    
public:
    Explosion(int centerX, int centerY, int minRadius, int maxRadius);
    
    // Методы Figure
    void draw() override;
    void erase() override;
    void move() override;
    bool isActive() const override { return active; }
    void setActive(bool a) override { active = a; }
    
private:
    void createParticles(int minRadius, int maxRadius);
    bool shouldMove() const;
};
