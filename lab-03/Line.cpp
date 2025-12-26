#include "Line.h"
#include <cstdlib>
#include <iostream>
#include <thread>
#include <chrono>

Line::Line(int startX, int startY, int len, int spd, bool epi,
           int expProb, int minExpRad, int maxExpRad)
    : length(len),
      speed(spd),
      epilepsy(epi),
      amplitude(1),
      startX(startX),
      startY(startY),
      currentLength(0),
      active(true),
      direction(1),
      explosionProbability(expProb),
      minExplosionRadius(minExpRad),
      maxExplosionRadius(maxExpRad)
{
}

void Line::draw() {
    for (int i = 0; i < currentLength; i++) {
        if (symbols[i].getY() > 0) {
            symbols[i].draw();
        }
    }
}

void Line::erase() {
    for (auto& s : symbols) {
        s.erase();
    }
}

void Line::move() {
    if (!active) return;
    
    // Стираем старые символы
    erase();
    
    // Добавляем новый символ
    addNewSymbol();
    
    // Удаляем лишние символы
    removeOldSymbols();
    
    // Рисуем обновленную линию
    draw();
    
    std::cout.flush();
    
    // Проверяем достижение верха экрана
    if (currentLength > 0 && symbols[currentLength - 1].getY() <= 0) {
        active = false;
        erase();
        std::cout.flush();
    }
    
    // Задержка для контроля скорости
    std::this_thread::sleep_for(std::chrono::milliseconds(1000 / speed));
}

bool Line::checkExplosion() const {
    if (!active || symbols.empty()) return false;
    
    // Вероятность взрыва: 1 из explosionProbability
    int chance = rand() % 1000 + 1;
    return (chance <= explosionProbability);
}

void Line::explode() {
    if (currentLength > 0) {
        // Удаляем головной символ (первый в векторе)
        symbols.erase(symbols.begin());
        currentLength--;
        
        // Если линия пуста, деактивируем ее
        if (currentLength == 0) {
            active = false;
        }
    }
}

int Line::getHeadX() const {
    if (symbols.empty()) return startX;
    return symbols[0].getX();
}

int Line::getHeadY() const {
    if (symbols.empty()) return startY;
    return symbols[0].getY();
}

void Line::addNewSymbol() {
    int newX, newY;
    
    if (symbols.empty()) {
        newX = startX;
        newY = startY;
    } else {
        int topX = symbols[0].getX();
        int topY = symbols[0].getY();
        
        newY = topY - 1;
        direction = -direction;
        newX = topX + (direction * amplitude);
    }
    
    symbols.insert(symbols.begin(), Symbol(rand() % 94 + 33, newX, newY, epilepsy));
    currentLength++;
}

void Line::removeOldSymbols() {
    if (currentLength > length) {
        symbols.pop_back();
        symbols.pop_back();
        currentLength -= 2;
    }
}
