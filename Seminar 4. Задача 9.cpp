#include <iostream>

// Класс автономной системы управления высотой и тягой ракеты
class AutonomousControl {
private: // закрытая секция: параметры полёта защищены от прямого изменения извне
    double altitude;       // текущая высота (м)
    double thrust;         // текущая тяга двигателя (Н)
    double targetAltitude; // целевая высота (м)

public: // открытый интерфейс класса: конструктор и методы доступны в main()
    // Конструктор с параметрами: задаёт начальную высоту, тягу и целевую высоту
    AutonomousControl(double alt, double thr, double targetAlt)
        : altitude(alt), thrust(thr), targetAltitude(targetAlt) {}

    // Метод регулирования тяги: увеличивает тягу, если ракета ниже целевой высоты, иначе уменьшает
    void updateControl() {
        if (altitude < targetAltitude) {
            thrust += 100.0;
        } else {
            thrust -= 100.0;
            if (thrust < 0.0) {
                thrust = 0.0; // защита от отрицательной тяги
            }
        }
    }

    // Метод пошаговой симуляции: обновляет высоту за шаг времени dt
    void simulateStep(double dt) {
        altitude += (thrust / 500.0) * dt;
    }

    // Метод вывода текущих параметров (const — не меняет состояние объекта)
    void printStatus() const {
        std::cout << "Высота: " << altitude << "м, тяга: " << thrust << std::endl;
    }
};

int main() {
    // Создаём объект автономного управления с параметрами из примера
    AutonomousControl ac(0, 2000, 5000);

    // Моделируем 5 шагов полёта с шагом 1.0 секунду
    for (int i = 0; i < 5; ++i) {
        ac.updateControl();
        ac.simulateStep(1.0);
        ac.printStatus();
    }

    return 0;
}
