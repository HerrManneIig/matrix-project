#include "Symbol.h"  // Подключаем заголовок с классом Symbol

// Конструктор класса Symbol
Symbol::Symbol(char c, int x, int y, bool epilepsy) : ch(c), x(x), y(y) {
    if (epilepsy)
        color = 16 + rand() % 240;   // Если эпилепсия включена — случайный цвет (ANSI 16–255)
    else
        color = 46;                  // Если выключена — зелёный (код 46)
}

// Метод draw() — рисует символ в консоли
void Symbol::draw() const {
    ConsoleUtils::setCursorPosition(x, y); // Ставим курсор в нужное место
    ConsoleUtils::setColor(color);         // Устанавливаем цвет
    std::cout << ch;                       // Выводим сам символ
    ConsoleUtils::resetColor();            // Сбрасываем цвет обратно
}

// Метод erase() — стирает символ с экрана
void Symbol::erase() const {
    ConsoleUtils::setCursorPosition(x, y); // Ставим курсор на позицию символа
    std::cout << " ";                      // Выводим пробел
}

// Метод moveUp() — сдвигает символ вверх
void Symbol::moveUp() {
    y--; // Уменьшаем координату Y
}

