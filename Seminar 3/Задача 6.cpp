#include <iostream>
#include <vector>
#include <algorithm> // для std::remove_if
#include <iomanip>

// Функция расчёта высоты ракеты по формуле h(t) = v0 * t - 0.5 * g * t^2
double calculateHeight(double v0, double g, double t) {
    return v0 * t - 0.5 * g * t * t;
}

int main() {
    // Задаём начальные параметры полёта (из Задачи 1)
    const double v0 = 50.0; // начальная скорость, м/с
    const double g = 9.8;   // ускорение свободного падения, м/с^2
    const double dt = 1.0;  // шаг времени, с

    // Создаём и заполняем вектор высот траектории
    std::vector<double> heights;
    for (double t = 0.0; t <= 1000.0; t += dt) {
        double h = calculateHeight(v0, g, t);
        if (h < 0.0) {
            break;
        }
        heights.push_back(h);
    }

    // Выводим исходный вектор высот до фильтрации
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Исходные высоты (м): ";
    for (double h : heights) {
        std::cout << h << " ";
    }
    std::cout << std::endl;

    // Удаляем все значения ниже 10 м с помощью erase-remove_if
    // std::remove_if сдвигает подходящие элементы в начало и возвращает итератор на новый конец
    auto new_end = std::remove_if(heights.begin(), heights.end(), [](double h) {
        return h < 10.0;
    });
    // erase физически удаляет лишние элементы из конца вектора и уменьшает его размер
    heights.erase(new_end, heights.end());

    // Выводим обновлённый список высот
    std::cout << "После удаления (< 10 м): ";
    if (heights.empty()) {
        std::cout << "все значения удалены (вектор пуст).";
    } else {
        for (double h : heights) {
            std::cout << h << " ";
        }
    }
    std::cout << std::endl;

    return 0;
}
