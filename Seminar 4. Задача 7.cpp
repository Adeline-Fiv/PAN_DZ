#include <iostream>
#include <iomanip>

// Класс бортового компьютера для симуляции параметров полёта
class FlightComputer {
private: // закрытая секция: параметры полёта защищены от прямого изменения извне (инкапсуляция)
    double altitude; // высота (м)
    double velocity; // скорость (м/с)
    double fuel;     // запас топлива (кг)
    double thrust;   // тяга двигателя (Н)
    double time;     // текущее время симуляции (с)

public: // открытый интерфейс класса: конструктор и методы доступны в main()
    // Конструктор с параметрами: задаёт начальные высоту, скорость, топливо и тягу
    FlightComputer(double alt, double vel, double f, double thr)
        : altitude(alt), velocity(vel), fuel(f), thrust(thr), time(0.0) {}

    // Метод пошаговой симуляции: обновляет скорость, высоту, топливо и время за шаг dt
    void simulateStep(double dt) {
        if (fuel > 0.0) {
            velocity += (thrust / 1000.0 - 9.8) * dt;
            altitude += velocity * dt;
            fuel -= dt * 2.0;
            if (fuel < 0.0) {
                fuel = 0.0; // топливо не может стать отрицательным
            }
        } else {
            // Если топливо закончилось, действует только сила тяжести
            velocity += (-9.8) * dt;
            altitude += velocity * dt;
        }
        time += dt;
    }

    // Метод вывода текущего состояния полёта (const — не меняет состояние объекта)
    void printStatus() const {
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "t=" << time << "с: "
                  << "высота=" << altitude << "м, "
                  << "скорость=" << velocity << "м/с, "
                  << "топливо=" << fuel << std::endl;
    }
};

int main() {
    // Создаём объект бортового компьютера с параметрами из примера
    FlightComputer fc(0, 0, 100, 12000);

    // Выполняем 5 шагов симуляции по 0.5 секунды
    for (int i = 0; i < 5; i++) {
        fc.simulateStep(0.5);
        fc.printStatus();
    }

    return 0;
}
