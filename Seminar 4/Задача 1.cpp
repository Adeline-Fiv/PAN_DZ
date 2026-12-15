#include <iostream>

// Класс навигационного датчика
class Sensor {
private:
    double signalStrength; // сила сигнала (в дБ)
    bool isActive;         // состояние датчика

public: // открытый интерфейс класса: методы, доступные для вызова в main()
    // Конструктор задаёт начальную силу сигнала и включает датчик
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
// Сеттер: безопасно изменяет закрытое поле с проверкой корректности
    void setSignalStrength(double s) {
        if (s < 0.0) {
            signalStrength = 0.0;
        } else {
            signalStrength = s;
        }
    }

    // Геттер силы сигнала
// Геттер: возвращает значение закрытого поля без возможности его изменить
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
    // Создаём объект датчика с начальным сигналом
    Sensor s1(45.5);
    s1.printStatus();

    // Пытаемся задать отрицательное значение
    s1.setSignalStrength(-10);
    s1.printStatus();

    // Выключаем датчик и проверяем состояние
    s1.deactivate();
    s1.printStatus();

    return 0;
}
