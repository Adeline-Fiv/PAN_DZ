#include <iostream>
#include <vector>
#include <iomanip>
#include <string>

// Функция расчёта скорости ракеты по формуле v(t) = v0 - g * t
double calculateVelocity(double v0, double g, double t) {
    return v0 - g * t;
}

int main() {
    //Объявление констант
    const double v0 = 50.0;              // начальная скорость, м/с
    const double g = 9.8;                // ускорение свободного падения, м/с^2
    const double dt = 1.0;               // шаг времени, с
    const double t_max = 2.0 * v0 / g;   // время полёта до падения (h = 0), с

    if (v0 <= 0.0) {
        std::cout << "Начальная скорость v0 должна быть больше 0. Ракета не взлетит" << std::endl;
        return 1;
    }

    // Создание векторов времени и скоростей
    std::vector<double> times;
    std::vector<double> velocities;

    int estimated_size = static_cast<int>(t_max / dt) + 2;
    times.reserve(estimated_size);
    velocities.reserve(estimated_size);

    //Моделирование изменения скорости по шагам времени
    for (double t = 0.0; t <= t_max; t += dt) {
        double v = calculateVelocity(v0, g, t);
        
        // Проверка на большие отрицательные скорости
        if (v < -v0) {
            break;
        }
        
        times.push_back(t);
        velocities.push_back(v);
    }

    // Вывод таблицы
    std::cout << std::setw(12) << "Время (с)" 
              << std::setw(18) << "Скорость (м/с)" << std::endl;
    std::cout << std::string(30, '-') << std::endl;

    std::cout << std::fixed << std::setprecision(2);
    for (size_t i = 0; i < times.size(); ++i) {
        std::cout << std::setw(12) << times[i] 
                  << std::setw(18) << velocities[i] << std::endl;
    }

    //Точный момент смены знака скорости (апогей траектории, v = 0)
    double t_zero_v = v0 / g;
    std::cout << std::string(30, '-') << std::endl;
    std::cout << "Момент смены знака скорости (v = 0): t = " << t_zero_v << " с" << std::endl;

    return 0;
}
