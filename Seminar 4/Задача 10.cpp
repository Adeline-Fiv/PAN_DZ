#include <iostream>
#include <vector>
#include <cmath>

// Класс для анализа маршрута и пройденного расстояния летательного аппарата
class DroneFlight {
private: // закрытая секция: векторы координат и дистанция защищены от прямого доступа
    std::vector<double> x; // массив координат X точек маршрута
    std::vector<double> y; // массив координат Y точек маршрута
    double totalDistance;  // суммарное пройденное расстояние (м)

public: // открытый интерфейс класса: конструктор и методы доступны в main()
    // Конструктор по умолчанию: инициализирует начальную точку (0, 0) и обнуляет дистанцию
    DroneFlight() : totalDistance(0.0) {
        x.push_back(0.0);
        y.push_back(0.0);
    }

    // Метод добавления новой точки маршрута и пересчёта пройденного расстояния
    void addPoint(double newX, double newY) {
        if (!x.empty()) {
            double dx = newX - x.back();
            double dy = newY - y.back();
            totalDistance += std::sqrt(dx * dx + dy * dy);
        }
        x.push_back(newX);
        y.push_back(newY);
    }

    // Геттер суммарного пройденного расстояния (const — не меняет состояние объекта)
    double getTotalDistance() const {
        return totalDistance;
    }

    // Метод вывода всех точек маршрута
    void printPath() const {
        std::cout << "Точки маршрута:" << std::endl;
        for (size_t i = 0; i < x.size(); ++i) {
            std::cout << "(" << x[i] << ", " << y[i] << ")" << std::endl;
        }
    }
};

int main() {
    // Создаём объект полёта дрона (начальная точка (0, 0) добавляется в конструкторе)
    DroneFlight d;

    // Добавляем последующие точки маршрута из примера
    d.addPoint(3, 4);
    d.addPoint(6, 8);

    // Выводим весь маршрут и суммарную пройденную дистанцию
    d.printPath();
    std::cout << "Пройдено: " << d.getTotalDistance() << " м" << std::endl;

    return 0;
}
