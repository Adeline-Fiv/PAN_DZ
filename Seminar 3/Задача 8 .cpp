#include <iostream>
#include <vector>
#include <algorithm> // для std::max_element и std::find_if
#include <iterator>  // для std::distance
#include <iomanip>
#include <string>

// Функция расчёта высоты ракеты по формуле h(t) = v0 * t - 0.5 * g * t^2
double calculateHeight(double v0, double g, double t) {
    return v0 * t - 0.5 * g * t * t;
}

// Структура для хранения сводных показателей траектории одной ракеты
struct TrajectoryStats {
    double max_height;
    double time_of_max;
    bool has_fallen;
    double time_of_fall;
};

// Функция анализа траектории: поиск максимума и момента падения
TrajectoryStats analyzeTrajectory(const std::vector<double>& times, const std::vector<double>& heights) {
    TrajectoryStats stats = {0.0, 0.0, false, 0.0};
    if (heights.empty()) {
        return stats;
    }

    //Поиск максимальной высоты и соответствующего ей времени
    auto max_it = std::max_element(heights.begin(), heights.end());
    size_t idx_max = std::distance(heights.begin(), max_it);
    stats.max_height = *max_it;
    stats.time_of_max = times[idx_max];

    //Поиск момента падения после старта (начинаем со следующего шага после t = 0, если heights[0] == 0)
    auto start_it = heights.begin();
    if (heights.size() > 1 && heights[0] == 0.0) {
        ++start_it;
    }

    auto fall_it = std::find_if(start_it, heights.end(), [](double h) {
        return h <= 0.0;
    });

    if (fall_it != heights.end()) {
        size_t idx_fall = std::distance(heights.begin(), fall_it);
        stats.has_fallen = true;
        stats.time_of_fall = times[idx_fall];
    }

    return stats;
}

int main() {
    const double g = 9.8;     // ускорение свободного падения, м/с^2
    const double dt = 1.0;    // шаг времени, с
    const double t_max = 12.0; // диапазон моделирования, с

    // Задаём начальные скорости двух разных ракет
    const double v0_1 = 50.0; // скорость 1-й ракеты, м/с (упадёт в пределах 12 с)
    const double v0_2 = 65.0; // скорость 2-й ракеты, м/с (останется в воздухе к концу 12 с)

    std::vector<double> times1, heights1;
    std::vector<double> times2, heights2;

    // Заполняем траектории обеих ракет
    for (double t = 0.0; t <= t_max; t += dt) {
        times1.push_back(t);
        heights1.push_back(calculateHeight(v0_1, g, t));

        times2.push_back(t);
        heights2.push_back(calculateHeight(v0_2, g, t));
    }

    // Анализируем параметры полёта каждой ракеты
    TrajectoryStats r1 = analyzeTrajectory(times1, heights1);
    TrajectoryStats r2 = analyzeTrajectory(times2, heights2);

    // Выводим краткую таблицу сравнения
    std::cout << std::fixed << std::setprecision(2);
    std::cout << std::left << std::setw(14) << "Ракета"
              << std::setw(16) << "max_height (м)"
              << std::setw(16) << "time_of_max (с)"
              << std::setw(18) << "time_of_fall (с)" << std::endl;
    std::cout << std::string(64, '-') << std::endl;

    std::cout << std::left << std::setw(14) << "Ракета 1"
              << std::setw(16) << r1.max_height
              << std::setw(16) << r1.time_of_max
              << std::setw(18) << (r1.has_fallen ? std::to_string(r1.time_of_fall).substr(0, 5) : "в воздухе") << std::endl;

    std::cout << std::left << std::setw(14) << "Ракета 2"
              << std::setw(16) << r2.max_height
              << std::setw(16) << r2.time_of_max
              << std::setw(18) << (r2.has_fallen ? std::to_string(r2.time_of_fall).substr(0, 5) : "в воздухе") << std::endl;
    std::cout << std::string(64, '-') << std::endl;

    // Сравниваем максимальную высоту
    if (r1.max_height > r2.max_height) {
        std::cout << "Выше поднялась: Ракета 1" << std::endl;
    } else if (r2.max_height > r1.max_height) {
        std::cout << "Выше поднялась: Ракета 2" << std::endl;
    } else {
        std::cout << "Обе ракеты достигли одинаковой максимальной высоты" << std::endl;
    }

    // Сравниваем время нахождения в воздухе
    if (!r1.has_fallen && !r2.has_fallen) {
        std::cout << "Дольше в воздухе: обе ракеты всё ещё в воздухе" << std::endl;
    } else if (!r1.has_fallen) {
        std::cout << "Дольше в воздухе: Ракета 1 (ещё не упала)" << std::endl;
    } else if (!r2.has_fallen) {
        std::cout << "Дольше в воздухе: Ракета 2 (ещё не упала)" << std::endl;
    } else if (r1.time_of_fall > r2.time_of_fall) {
        std::cout << "Дольше в воздухе: Ракета 1" << std::endl;
    } else if (r2.time_of_fall > r1.time_of_fall) {
        std::cout << "Дольше в воздухе: Ракета 2" << std::endl;
    } else {
        std::cout << "Обе ракеты находились в воздухе одинаковое время" << std::endl;
    }

    return 0;
}
