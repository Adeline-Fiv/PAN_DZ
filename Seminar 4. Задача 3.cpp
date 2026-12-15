#include <iostream>
#include <iomanip>

// Класс двигателя ракеты
class Engine {
private: // закрытая секция: параметры двигателя защищены от прямого изменения извне
    double thrust;   // тяга двигателя (Н)
    double fuelFlow; // массовый расход топлива (кг/с)

public: // открытый интерфейс класса: конструктор и методы доступны в main()
    // Конструктор с параметрами: задаёт тягу и расход топлива
    Engine(double T, double F) : thrust(T), fuelFlow(F) {}

    // Метод расчёта удельного импульса (const — не меняет состояние объекта)
    double getSpecificImpulse() const {
        if (fuelFlow <= 0.0) {
            return 0.0; // защита от деления на ноль
        }
        return thrust / (fuelFlow * 9.81);
    }

    // Метод вывода параметров двигателя и удельного импульса
    void printInfo() const {
        std::cout << "Тяга: " << thrust << " Н | "
                  << "Расход: " << fuelFlow << " кг/с | "
                  << "Удельный импульс: " << std::fixed << std::setprecision(2)
                  << getSpecificImpulse() << " с" << std::endl;
    }
};

int main() {
    // Создаём объект двигателя с тягой 5000 Н и расходом 2.5 кг/с
    Engine e1(5000, 2.5);

    // Выводим информацию о двигателе
    e1.printInfo();

    return 0;
}
