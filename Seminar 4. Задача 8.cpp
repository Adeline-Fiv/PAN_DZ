#include <iostream>

// Класс навигационной системы с коррекцией по GPS
class NavigationSystem {
private: // закрытая секция: координаты, скорости и флаг GPS защищены от прямого доступа
    double x;           // текущая координата X (м)
    double y;           // текущая координата Y (м)
    double velocityX;   // проекция скорости на ось X (м/с)
    double velocityY;   // проекция скорости на ось Y (м/с)
    bool gpsAvailable;  // флаг доступности сигнала GPS

public: // открытый интерфейс класса: конструктор и методы доступны в main()
    // Конструктор с параметрами: задаёт начальные координаты, скорости и статус GPS
    NavigationSystem(double initX, double initY, double vx, double vy, bool gps)
        : x(initX), y(initY), velocityX(vx), velocityY(vy), gpsAvailable(gps) {}

    // Метод интегрирования координат: обновляет положение за шаг времени dt
    void integratePosition(double dt) {
        x += velocityX * dt;
        y += velocityY * dt;
    }

    // Метод коррекции по GPS: усредняет текущие и реальные координаты, если GPS доступен
    void correctGPS(double realX, double realY) {
        if (gpsAvailable) {
            x = (x + realX) / 2.0;
            y = (y + realY) / 2.0;
        }
    }

    // Метод вывода текущих координат (const — не меняет состояние объекта)
    void printPosition() const {
        std::cout << "Скорректированные координаты: (" << x << ", " << y << ")" << std::endl;
    }
};

int main() {
    // Создаём объект навигационной системы с параметрами из примера
    NavigationSystem nav(0, 0, 100, 50, true);

    // Моделируем движение за 1 секунду и выполняем коррекцию по GPS
    nav.integratePosition(1);
    nav.correctGPS(110, 60);

    // Выводим итоговые координаты
    nav.printPosition();

    return 0;
}
