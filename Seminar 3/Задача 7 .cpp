#include <iostream>
#include <vector>
#include <algorithm> // для std::find_if
#include <iterator>  // для std::distance
#include <iomanip>

// Функция расчёта высоты ракеты по формуле h(t) = v0 * t - 0.5 * g * t^2
double calculateHeight(double v0, double g, double t) {
    return v0 * t - 0.5 * g * t * t;
}

int main() {
    // Задаём начальные параметры полёта
    const double v0 = 50.0;   // начальная скорость, м/с
    const double g = 9.8;     // ускорение свободного падения, м/с^2
    const double dt = 1.0;    // шаг времени, с
    const double t_max = 15.0; // диапазон моделирования (с запасом до падения), с

    // Создаём и заполняем векторы времени и высот
    std::vector<double> times;
    std::vector<double> heights;

    for (double t = 0.0; t <= t_max; t += dt) {
        times.push_back(t);// Сохраняем текущее время и текущую высоту в конец соответствующих векторов
        heights.push_back(calculateHeight(v0, g, t));
    }

    // Выводим таблицу траектории для наглядности
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "t (с) | h (м)" << std::endl;
    std::cout << "---------------" << std::endl;
    for (size_t i = 0; i < times.size(); ++i) {
        std::cout << std::setw(5) << times[i] << " | " << heights[i] << std::endl;
    }
    std::cout << "---------------" << std::endl;

    // Ищем первый элемент, где высота стала <= 0.0 (момент падения)
    auto it = std::find_if(heights.begin(), heights.end(), [](double h) {
        return h <= 0.0;
    });

    // Проверяем результат поиска и выводим момент падения
    if (it == heights.end()) {
        std::cout << "Падения не было в заданном диапазоне времени." << std::endl;
    } else {
        size_t idx = std::distance(heights.begin(), it);
        double t_fall = times[idx];
        std::cout << "Первый момент падения: t = " << t_fall << " с, высота h = " << heights[idx] << " м" << std::endl;
    }

    return 0;
}
