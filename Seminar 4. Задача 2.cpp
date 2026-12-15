#include <iostream>

// Класс стартовой траектории полёта
class Trajectory {
private: // закрытая секция: поля защищены от прямого изменения извне (инкапсуляция)
    double startX; // координата старта по X
    double startY; // координата старта по Y
    double angle;  // угол подъёма (в градусах)

public: // открытый интерфейс класса: методы доступны для вызова в main()
    // Конструктор по умолчанию: обнуляет все координаты и угол
    Trajectory() : startX(0.0), startY(0.0), angle(0.0) {}

    // Конструктор с параметрами: инициализирует поля переданными значениями
    Trajectory(double x, double y, double ang)
        : startX(x), startY(y), angle(ang) {}

    // Метод вывода параметров траектории (const — не изменяет состояние объекта)
    void printTrajectory() const {
        std::cout << "Старт: (" << startX << ", " << startY << "), угол: " << angle << "°" << std::endl;
    }
};

int main() {
    // Создаём объект через конструктор по умолчанию (0, 0, 0)
    Trajectory t1;

    // Создаём объект через конструктор с параметрами (100, 200, 45)
    Trajectory t2(100, 200, 45);

    // Выводим данные обеих траекторий
    t1.printTrajectory();
    t2.printTrajectory();

    return 0;
}
