#include "Explosion.h"
#include <cstdlib>
#include <iostream>
#include <thread>
#include <chrono>
#include <cmath>

Explosion::Explosion(int centerX, int centerY, int minRadius, int maxRadius)
    : centerX(centerX), centerY(centerY), currentRadius(minRadius), 
      maxRadius(maxRadius), active(true)
{
    lastMoveTime = std::chrono::steady_clock::now();
    createParticles(minRadius, maxRadius);
}

void Explosion::draw() {
    for (auto& particle : particles) {
        if (particle.distance <= currentRadius) {
            particle.symbol.draw();
        }
    }
}

void Explosion::erase() {
    for (auto& particle : particles) {
        particle.symbol.erase();
    }
}

void Explosion::move() {
    if (!active) return;
    
    if (!shouldMove()) {
        return;
    }
    
    // Стираем старые частицы
    erase();
    
    // Увеличиваем радиус
    currentRadius++;
    
    // Обновляем время последнего движения
    lastMoveTime = std::chrono::steady_clock::now();
    
    // Если достигли максимального радиуса, деактивируем взрыв
    if (currentRadius >= maxRadius) {
        active = false;
        erase();
        return;
    }
    
    // Рисуем обновленные частицы
    draw();
    
    std::cout.flush();
}

void Explosion::createParticles(int minRadius, int maxRadius) {
    // 8 направлений для взрыва
    int directions[8][2] = {
        {0, -1},    // вверх
        {1, -1},    // вправо-вверх
        {1, 0},     // вправо
        {1, 1},     // вправо-вниз
        {0, 1},     // вниз
        {-1, 1},    // влево-вниз
        {-1, 0},    // влево
        {-1, -1}    // влево-вверх
    };
    
    for (int r = minRadius; r <= maxRadius; r++) {
        for (int d = 0; d < 8; d++) {
            int dx = directions[d][0];
            int dy = directions[d][1];
            
            // Пропускаем, если выходим за границы консоли
            int x = centerX + dx * r;
            int y = centerY + dy * r;
            
            if (x < 1 || x > 80 || y < 1 || y > 24) {
                continue;
            }
            
            // Случайный символ для каждой частицы
            char ch = rand() % 94 + 33;
            
            // Создаем символ с эпилепсией для случайного цвета
            Symbol symbol(ch, x, y, true);
            
            // Создаем частицу с использованием конструктора
            ExplosionParticle particle(symbol, dx, dy, r, maxRadius);
            
            particles.push_back(particle);
        }
    }
}

bool Explosion::shouldMove() const {
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastMoveTime).count();
    
    // Скорость взрыва: 2 символа в секунду = 500ms на символ
    return elapsed >= 500;
}
