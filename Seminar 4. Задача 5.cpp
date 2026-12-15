#include <iostream>

// Класс автопилота
class Autopilot {
private: // закрытая секция: поля защищены от прямого изменения извне (инкапсуляция)
    double courseAngle; // курс (°)
    double altitude;    // высота (м)

public: // открытый интерфейс класса: конструктор и методы доступны в main()
    // Конструктор с параметрами: задаёт начальный курс и высоту
    Autopilot(double course, double alt)
        : courseAngle(course), altitude(alt) {}

    // Метод изменения курса на заданную величину delta
    void changeCourse(double delta) {
        courseAngle += delta;
    }

    // Метод изменения высоты на заданную величину delta
    void changeAltitude(double delta) {
        altitude += delta;
    }

    // Метод вывода текущего состояния автопилота (const — не меняет состояние объекта)
    void printStatus() const {
        std::cout << "Курс: " << courseAngle << "°, высота: " << altitude << " м" << std::endl;
    }
};

int main() {
    // Создаём объект автопилота с начальным курсом 90° и высотой 1000 м
    Autopilot a1(90, 1000);

    // Корректируем курс (+10°) и высоту (+500 м)
    a1.changeCourse(10);
    a1.changeAltitude(500);

    // Выводим итоговые параметры
    a1.printStatus();

    return 0;
}
