#include <iostream>

// Класс гироскопа
class Gyroscope {
private: // закрытая секция: поля защищены от прямого изменения извне (инкапсуляция)
    double angularVelocity;   // скорость вращения (°/с)
    bool calibrationRequired; // флаг необходимости калибровки

public: // открытый интерфейс класса: конструктор и методы доступны в main()
    // Конструктор с параметрами: инициализирует скорость вращения и флаг калибровки
    Gyroscope(double velocity, bool req)
        : angularVelocity(velocity), calibrationRequired(req) {}

    // Метод проведения калибровки: сбрасывает флаг необходимости калибровки
    void calibrate() {
        calibrationRequired = false;
    }

    // Метод вывода текущего состояния гироскопа (const — не меняет состояние объекта)
    void printStatus() const {
        std::cout << "Скорость: " << angularVelocity << " °/с | "
                  << (calibrationRequired ? "Калибровка требуется" : "Калибровка не требуется")
                  << std::endl;
    }
};

int main() {
    // Создаём объект гироскопа со скоростью 120.5 °/с и требуемой калибровкой
    Gyroscope g1(120.5, true);
    g1.printStatus();

    // Проводим калибровку и повторно выводим состояние
    g1.calibrate();
    g1.printStatus();

    return 0;
}
