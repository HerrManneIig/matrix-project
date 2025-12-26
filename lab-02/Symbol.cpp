#include "Symbol.h"

Symbol::Symbol(char c, int x, int y, bool epilepsy) : ch(c), x(x), y(y) {
    if (epilepsy)
        color = 16 + rand() % 240;
    else
        color = 46;
}

void Symbol::draw() const {
    ConsoleUtils::setCursorPosition(x, y);
    ConsoleUtils::setColor(color);
    std::cout << ch;
    ConsoleUtils::resetColor();
}

void Symbol::erase() const {
    ConsoleUtils::setCursorPosition(x, y);
    std::cout << " ";
}

void Symbol::moveUp() {
    y--;
}
