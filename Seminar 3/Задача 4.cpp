#include <iostream>
#include <vector>
#include <numeric>
#include <iomanip>

// Функция расчёта скорости ракеты по формуле v(t) = v0 - g * t
double calculateVelocity(double v0, double g, double t) {
    return v0 - g * t;
}

int main() {
    // Объявление констант и получение вектора velocities
    const double v0 = 50.0;              // начальная скорость, м/с
    const double g = 9.8;                // ускорение свободного падения, м/с^2
    const double dt = 1.0;               // шаг времени, с
    const double t_max = 2.0 * v0 / g;   // время полёта до падения (h = 0), с

    if (v0 <= 0.0) {
        std::cout << "Начальная скорость v0 должна быть больше 0. Ракета не взлетит." << std::endl;
        return 1;
    }

    std::vector<double> times;
    std::vector<double> velocities;

    int estimated_size = static_cast<int>(t_max / dt) + 2;
    times.reserve(estimated_size);
    velocities.reserve(estimated_size);

    for (double t = 0.0; t <= t_max; t += dt) {
        double v = calculateVelocity(v0, g, t);
        if (v < -v0) {
            break;
        }
        times.push_back(t);// добавляем текущий момент времени в конец вектора
        velocities.push_back(v);
    }

    // Проверка на пустоту вектора (требование Задачи 4)
    if (velocities.empty()) {
        std::cout << "Вектор скоростей пуст. Невозможно вычислить среднюю скорость." << std::endl;
        return 1;
    }

    //Суммирование значений с помощью std::accumulate и расчёт среднего арифметического
    double sum = std::accumulate(velocities.begin(), velocities.end(), 0.0);
    double avg = sum / velocities.size();

    //Вывод результатов
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "=== Расчёт средней скорости полёта ===" << std::endl;
    std::cout << "Количество измерений: " << velocities.size() << std::endl;
    std::cout << "Сумма скоростей:      " << sum << " м/с" << std::endl;
    std::cout << "Средняя скорость:     " << avg << " м/с" << std::endl;

    return 0;
}
