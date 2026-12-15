#include <iostream>
#include <vector>
#include <iomanip>
#include <string>

int main() {
    //Объявление констант
    const double v0 = 50.0; // начальная скорость, м/с
    const double g = 9.8;   // ускорение свободного падения, м/с^2
    const double dt = 1.0;  // шаг времени, с

    //Обработка граничного случая: проверка начальной скорости
    if (v0 <= 0.0) {
        std::cout << "Начальная скорость v0 должна быть больше 0. Ракета не взлетит." << std::endl;
        return 1;
    }

    //Создание векторов для хранения времени и высоты
    std::vector<double> times;
    std::vector<double> heights;

    //Предварительное резервирование памяти для оптимизации (избежание реаллокаций)
    int estimated_size = static_cast<int>(v0 * 2.0 / g / dt) + 2;
    times.reserve(estimated_size);
    heights.reserve(estimated_size);

    //Моделирование полета и заполнение векторов
    for (double t = 0.0; t <= 1000.0; t += dt) {
        double h = v0 * t - 0.5 * g * t * t;
        
        //Если высота стала отрицательной, ракета упала — прерываем цикл
        if (h < 0.0) {
            break;
        }
        
        times.push_back(t);
        heights.push_back(h);
    }

    //Вывод таблицы "время — высота" с использованием манипуляторов iomanip
    std::cout << std::setw(12) << "Время (с)" 
              << std::setw(18) << "Высота (м)" << std::endl;
    std::cout << std::string(30, '-') << std::endl;

    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < times.size(); ++i) {
        std::cout << std::setw(12) << times[i] 
                  << std::setw(18) << heights[i] << std::endl;
    }

    return 0;
}
