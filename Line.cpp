#include "Line.h"

Line::Line(int startX, int startY, int len, int spd, bool epi)
    : length(len),
      speed(spd),
      epilepsy(epi),
      amplitude(1),
      startX(startX),
      startY(startY),
      currentLength(0),
      active(true),
      direction(1)
{
}

bool Line::move() {
    if (!active) return false;
    
    for (auto& s : symbols) {
        s.erase();
    }
    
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
    
    if (currentLength > length) {
        symbols.pop_back();
        symbols.pop_back();
        currentLength -= 2;
    }
    
    for (int i = 0; i < currentLength; i++) {
        if (symbols[i].getY() > 0) {
            symbols[i].draw();
        }
    }
    
    std::cout.flush();
    
    if (currentLength > 0 && symbols[currentLength - 1].getY() <= 0) {
        active = false;
        for (auto& s : symbols) {
            s.erase();
        }
        std::cout.flush();
    }
    
    std::this_thread::sleep_for(std::chrono::milliseconds(1000 / speed));
    
    return active;
}
