#include <iostream>
#include <vector>
#include <iomanip>

// Функция расчёта высоты ракеты по формуле h(t) = v0 * t - 0.5 * g * t^2
double calculateHeight(double v0, double g, double t) {
    return v0 * t - 0.5 * g * t * t;
}

int main() {
    // Объявление констант из Задачи 1
    const double v0 = 50.0; // начальная скорость, м/с
    const double g = 9.8;   // ускорение свободного падения, м/с^2
    const double dt = 1.0;  // шаг времени, с

    // Проверка граничного случая для начальной скорости
    if (v0 <= 0.0) {
        std::cout << "Начальная скорость v0 должна быть больше 0. Ракета не взлетит" << std::endl;
        return 1;
    }

    // Создание векторов и заполнение траектории с обращением к функции calculateHeight
    std::vector<double> times;
    std::vector<double> heights;

    int estimated_size = static_cast<int>(v0 * 2.0 / g / dt) + 2;
    times.reserve(estimated_size);
    heights.reserve(estimated_size);

    for (double t = 0.0; t <= 1000.0; t += dt) {
        double h = calculateHeight(v0, g, t);
        if (h < 0.0) {
            break;
        }
        times.push_back(t);
        heights.push_back(h);
    }

    // Проверка на пустоту вектора
    if (heights.empty()) {
        std::cout << "Данных о высоте нет." << std::endl;
        return 1;
    }

    // Поиск индекса максимальной высоты (цикл с проверкой строгого неравенства >,
    // чтобы при плато из одинаковых максимумов возвращался первый из них)
    size_t idx_max = 0;
    for (size_t i = 1; i < heights.size(); ++i) {
        if (heights[i] > heights[idx_max]) {
            idx_max = i;
        }
    }

    // Форматированный вывод результатов
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "=== Результаты поиска максимальной высоты ===" << std::endl;
    std::cout << "Индекс максимума:    " << idx_max << std::endl;
    std::cout << "Время достижения:    " << times[idx_max] << " с" << std::endl;
    std::cout << "Максимальная высота: " << heights[idx_max] << " м" << std::endl;

    return 0;
}
