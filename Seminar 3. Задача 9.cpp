#include <iostream>
#include <vector>
#include <iomanip>
#include <string>

// Функция расчёта идеальной высоты ракеты по формуле h(t) = v0 * t - 0.5 * g * t^2
double calculateHeight(double v0, double g, double t) {
    return v0 * t - 0.5 * g * t * t;
}

// Функция сглаживания траектории методом скользящего среднего по трём соседним точкам
std::vector<double> smoothTrajectory(const std::vector<double>& h) {
    size_t n = h.size();
    std::vector<double> smoothed(n);

    if (n == 0) {
        return smoothed;
    }

    // Граничные элементы оставляем без изменений
    smoothed[0] = h[0];
    if (n > 1) {
        smoothed[n - 1] = h[n - 1];
    }

    // Основной цикл: для внутренних точек берём среднее из трёх соседних
    for (size_t i = 1; i + 1 < n; ++i) {
        smoothed[i] = (h[i - 1] + h[i] + h[i + 1]) / 3.0;
    }

    return smoothed;
}

int main() {
    const double v0 = 50.0; // начальная скорость, м/с
    const double g = 9.8;   // ускорение свободного падения, м/с^2
    const double dt = 1.0;  // шаг времени, с

    // Искусственный шум измерений датчика для тестирования сглаживания, м
    const std::vector<double> noise = {0.0, 2.5, -3.1, 4.0, -2.2, 3.5, -4.1, 2.0, -1.8, 3.0, -1.5};

    std::vector<double> times;
    std::vector<double> h_noisy;

    // Формируем вектор измеренной высоты с наложенным шумом
    size_t step = 0;
    for (double t = 0.0; t <= 1000.0; t += dt) {
        double h_ideal = calculateHeight(v0, g, t);
        if (h_ideal < 0.0) {
            break;
        }
        double current_noise = (step < noise.size()) ? noise[step] : 0.0;
        times.push_back(t);
        h_noisy.push_back(h_ideal + current_noise);
        ++step;
    }

    // Применяем скользящее среднее
    std::vector<double> h_smoothed = smoothTrajectory(h_noisy);

    // Выводим исходный (зашумлённый) и сглаженный векторы в виде двух колонок
    std::cout << std::fixed << std::setprecision(2);
    std::cout << std::setw(10) << "t (с)"
              << std::setw(18) << "С шумом (м)"
              << std::setw(18) << "Сглаженная (м)" << std::endl;
    std::cout << std::string(46, '-') << std::endl;

    for (size_t i = 0; i < h_noisy.size(); ++i) {
        std::cout << std::setw(10) << times[i]
                  << std::setw(18) << h_noisy[i]
                  << std::setw(18) << h_smoothed[i] << std::endl;
    }

    return 0;
}
