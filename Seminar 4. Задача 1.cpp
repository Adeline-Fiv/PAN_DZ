#include <iostream>

// Класс навигационного датчика
class Sensor {
private:
    double signalStrength; // сила сигнала (в дБ)
    bool isActive;         // состояние датчика

public:
    // Конструктор: задаёт начальную силу сигнала и включает датчик
    Sensor(double strength) : isActive(true) {
        setSignalStrength(strength);
    }

    // Включение датчика
    void activate() {
        isActive = true;
    }

    // Выключение датчика
    void deactivate() {
        isActive = false;
    }

    // Сеттер силы сигнала с проверкой на отрицательное значение
    void setSignalStrength(double s) {
        if (s < 0.0) {
            signalStrength = 0.0;
        } else {
            signalStrength = s;
        }
    }

    // Геттер силы сигнала
    double getSignalStrength() const {
        return signalStrength;
    }

    // Вывод текущего состояния датчика
    void printStatus() const {
        std::cout << (isActive ? "Датчик активен" : "Датчик выключен")
                  << " | Сила сигнала: " << signalStrength << " дБ" << std::endl;
    }
};

int main() {
    // Создаём объект датчика с начальным сигналом 45.5 дБ
    Sensor s1(45.5);
    s1.printStatus();

    // Пытаемся задать отрицательное значение (должно приравняться к 0)
    s1.setSignalStrength(-10);
    s1.printStatus();

    // Выключаем датчик и проверяем состояние
    s1.deactivate();
    s1.printStatus();

    return 0;
}
