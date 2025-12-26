#pragma once
#include <iostream>

class ConsoleUtils {
public:
    // Очистка всего экрана и перемещение курсора в верхний левый угол
    static void clearScreen() {
        std::cout << "\033[2J\033[H";
    }

    // Установка позиции курсора в консоли (x - столбец, y - строка)
    static void setCursorPosition(int x, int y) {
        std::cout << "\033[" << y << ";" << x << "H";
    }

    // Установка цвета текста по коду ANSI (0–255)
    static void setColor(int colorCode) {
        std::cout << "\033[38;5;" << colorCode << "m";
    }

    // Сброс цвета на стандартный
    static void resetColor() {
        std::cout << "\033[0m";
    }

    // Скрыть курсор
    static void hideCursor() {
        std::cout << "\033[?25l";
    }

    // Показать курсор
    static void showCursor() {
        std::cout << "\033[?25h";
    }
};
