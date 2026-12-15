#include <iostream>
#include <vector>
#include <iomanip>
#include <string>

// Структура для хранения координат точки в 3D-пространстве
struct Point {
    double x;
    double y;
    double z;
};

// Класс ракеты, хранящий её текущее положение и компоненты скорости
class Rocket {
private:
    Point pos;
    double vx, vy, vz;

public:
    // Конструктор для инициализации начальных координат и скоростей
    Rocket(double x0, double y0, double z0, double vx0, double vy0, double vz0)
        : pos{x0, y0, z0}, vx(vx0), vy(vy0), vz(vz0) {}

    // Перегрузка конструктора под вызов из условия: (высота/z, vx, vy, vz)
    Rocket(double z0, double vx0, double vy0, double vz0)
        : pos{0.0, 0.0, z0}, vx(vx0), vy(vy0), vz(vz0) {}

    // Обновление координат ракеты на шаге времени dt
    void updatePosition(double dt) {
        pos.x += vx * dt;
        pos.y += vy * dt;
        pos.z += vz * dt;
    }

    // Изменение вектора скорости (например, под действием ускорения или манёвра)
    void changeVelocity(double dvx, double dvy, double dvz) {
        vx += dvx;
        vy += dvy;
        vz += dvz;
    }

    // Получение текущих координат ракеты
    Point getPosition() const {
        return pos;
    }
};

int main() {
    const double dt = 1.0;    // шаг времени, с
    const double T = 10.0;    // общее время полёта, с
    const size_t N = 5;       // количество ракет в отряде

    // Создаём вектор ракет и заранее резервируем память на 5 объектов
    std::vector<Rocket> squad;
    squad.reserve(N);

    // Инициализируем 5 ракет с разными начальными координатами и скоростями
    squad.emplace_back(1000.0, 10.0,  0.0, 50.0);
    squad.emplace_back(900.0,  15.0, -5.0, 40.0);
    squad.emplace_back(800.0,  20.0, 10.0, 45.0);
    squad.emplace_back(1100.0, 12.0,  5.0, 35.0);
    squad.emplace_back(950.0,  18.0, -8.0, 55.0);

    // Создаём двумерный вектор для хранения траекторий каждой из 5 ракет
    std::vector<std::vector<Point>> trajectories(N);

    // Запускаем цикл симуляции полёта на 10 секунд
    for (double t = 0.0; t <= T; t += dt) {
        for (size_t i = 0; i < squad.size(); ++i) {
            // Сохраняем текущее положение ракеты в её траекторию
            trajectories[i].push_back(squad[i].getPosition());

            // Перемещаем ракету на следующий шаг времени (при необходимости учитываем ускорение)
            if (t + dt <= T) {
                squad[i].updatePosition(dt);
            }
        }
    }

    // Выводим конечные положения всех ракет после 10 секунд полёта
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "=== Конечные положения ракет через " << T << " с ===" << std::endl;
    std::cout << std::left << std::setw(10) << "Ракета"
              << std::setw(14) << "X (м)"
              << std::setw(14) << "Y (м)"
              << std::setw(14) << "Z (м)" << std::endl;
    std::cout << std::string(52, '-') << std::endl;

    for (size_t i = 0; i < squad.size(); ++i) {
        Point final_pos = squad[i].getPosition();
        std::cout << std::left << std::setw(10) << ("№" + std::to_string(i + 1))
                  << std::setw(14) << final_pos.x
                  << std::setw(14) << final_pos.y
                  << std::setw(14) << final_pos.z << std::endl;
    }

    return 0;
}
