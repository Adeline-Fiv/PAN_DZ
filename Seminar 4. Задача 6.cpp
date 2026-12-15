#include <iostream>
#include <iomanip>

// Класс ступени многоступенчатой ракеты
class RocketStage {
private: // закрытая секция: параметры ступени защищены от прямого изменения извне (инкапсуляция)
    double thrust;   // тяга (Н)
    double burnTime; // время работы (с)
    double mass;     // масса ступени (кг)

public: // открытый интерфейс класса: конструктор и методы доступны в main()
    // Конструктор с параметрами: задаёт тягу, время работы и массу ступени
    RocketStage(double T, double t, double m)
        : thrust(T), burnTime(t), mass(m) {}

    // Метод расчёта приращения скорости ΔV (const — не меняет состояние объекта)
    double getDeltaV() const {
        if (mass <= 0.0) {
            return 0.0; // защита от деления на ноль
        }
        return (thrust * burnTime) / mass;
    }

    // Метод вывода параметров ступени
    void printInfo() const {
        std::cout << "Тяга: " << thrust << " Н | "
                  << "Время работы: " << burnTime << " с | "
                  << "Масса: " << mass << " кг | "
                  << "ΔV: " << std::fixed << std::setprecision(2) << getDeltaV() << " м/с"
                  << std::endl;
    }
};

int main() {
    // Создаём три ступени ракеты с параметрами из примера
    RocketStage s1(5000, 10, 1000);
    RocketStage s2(7000, 8, 900);
    RocketStage s3(9000, 6, 800);

    // Выводим данные по каждой ступени
    s1.printInfo();
    s2.printInfo();
    s3.printInfo();

    // Вычисляем и выводим общую скорость ракеты после срабатывания всех ступеней
    double totalV = s1.getDeltaV() + s2.getDeltaV() + s3.getDeltaV();
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Итоговая скорость ракеты: " << totalV << " м/с" << std::endl;

    return 0;
}
