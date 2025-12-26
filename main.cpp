#include "AppManager.h"  // подключаем менеджер приложения

// Точка входа в программу
int main(int argc, char* argv[]) {
    AppManager app;       // создаём объект менеджера приложения
    app.run(argc, argv);  // запускаем основной процесс
    return 0;             // завершаем программу
}
