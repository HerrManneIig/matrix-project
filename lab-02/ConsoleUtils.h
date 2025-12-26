#pragma once
#include <iostream>

class ConsoleUtils {
public:
    static void clearScreen() {
        std::cout << "\033[2J\033[H";
    }

    static void setCursorPosition(int x, int y) {
        std::cout << "\033[" << y << ";" << x << "H";
    }

    static void setColor(int colorCode) {
        std::cout << "\033[38;5;" << colorCode << "m";
    }

    static void resetColor() {
        std::cout << "\033[0m";
    }

    static void hideCursor() {
        std::cout << "\033[?25l";
    }

    static void showCursor() {
        std::cout << "\033[?25h";
    }
};
