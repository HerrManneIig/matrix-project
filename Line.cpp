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
    
    // Стираем все символы змейки с экрана
    for (int i = 0; i < currentLength; i++) {
        symbols[i].erase();
    }
    
    // Вычисляем позицию для нового символа
    int newX, newY;
    
    if (symbols.empty()) {
        // Первый символ появляется строго на нижней границе
        newX = startX;
        newY = startY;
    } else {
        // Берем позицию самого верхнего символа
        int topX = symbols[0].getX();
        int topY = symbols[0].getY();
        
        // Новый символ появляется выше предыдущего верхнего
        newY = topY - 1;
        
        // Меняем направление для зигзага
        direction = -direction;
        
        // Вычисляем новую позицию X с учетом направления зигзага
        newX = topX + (direction * amplitude);
    }
    
    // Добавляем новый символ в начало списка (сверху змейки)
    symbols.insert(0, Symbol(rand() % 94 + 33, newX, newY, epilepsy));
    
    // Увеличиваем текущую длину змейки
    currentLength++;
    
    // Если превысили максимальную длину, удаляем ДВА самых нижних символа
    if (currentLength > length) {
        symbols.removeAt(symbols.size() - 1);  // Удаляем первый нижний символ
        symbols.removeAt(symbols.size() - 1);  // Удаляем второй нижний символ
        currentLength -= 2;  // Корректируем длину
    }
    
    // Рисуем все символы змейки
    for (int i = 0; i < currentLength; i++) {
        // Проверяем, находится ли символ в пределах экрана
        if (symbols[i].getY() > 0) {
            symbols[i].draw();
        }
    }
    
    // Обновляем экран, чтобы увидеть изменения
    std::cout.flush();
    
    // Проверяем, достиг ли самый нижний символ верха экрана
    if (currentLength > 0 && symbols[currentLength - 1].getY() <= 0) {
        // Змейка достигла верха - деактивируем ее
        active = false;
        // Стираем все символы змейки с экрана
        for (int i = 0; i < currentLength; i++) {
            symbols[i].erase();
        }
        std::cout.flush();  // Обновляем экран
    }
    
    // Задержка для контроля скорости движения
    std::this_thread::sleep_for(std::chrono::milliseconds(1000 / speed));
    
    // Возвращаем true, если змейка еще активна
    return active;
}
