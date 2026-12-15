#include <iostream> 
#include <vector>   
#include <iomanip>  // библиотека для красивого форматирования таблиц
#include <string>   

// Создаём собственную структуру Point 
struct Point {
    double x; // координата по оси X (метры)
    double y; // координата по оси Y (метры)
    double z; // координата по оси Z (метры)
};

//Функция для обновления координат точки на одном шаге времени dt (равномерное прямолинейное движение)
void updateCoordinates(Point& pos, double vx, double vy, double vz, double dt) {
    pos.x += vx * dt; // приращение координаты X за время dt
    pos.y += vy * dt; // приращение координаты Y за время dt
    pos.z += vz * dt; // приращение координаты Z за время dt
}

int main() {
    //Задаём начальные скорости ракеты по трём осям
    const double vx = 30.0; // скорость вдоль оси X, м/с
    const double vy = 20.0; // скорость вдоль оси Y, м/с
    const double vz = 40.0; // скорость вдоль оси Z, м/с

    //Задаём параметры моделирования по времени
    const double dt = 1.0;     // шаг моделирования по времени, с
    const double t_max = 10.0; // общее время моделирования полёта, с

    // Проверка на корректность шага и времени моделирования
    if (dt <= 0.0 || t_max < 0.0) {
        std::cout << "Ошибка: шаг времени dt должен быть больше 0, а t_max >= 0." << std::endl;
        return 1;
    }

    // Создаём векторы для хранения временных меток и 3D-траектории (вектор структур Point)
    std::vector<double> times;
    std::vector<Point> traj;

    // Заранее вычисляем примерное число шагов и резервируем память
    int estimated_steps = static_cast<int>(t_max / dt) + 2;
    times.reserve(estimated_steps);
    traj.reserve(estimated_steps);

    //Инициализируем начальное положение ракеты в момент старта (t = 0)
    Point current_pos = {0.0, 0.0, 0.0};

    // Моделируем движение ракеты
    for (double t = 0.0; t <= t_max; t += dt) {
        // Сохраняем текущее время и текущие координаты в конец соответствующих векторов
        times.push_back(t);           
        traj.push_back(current_pos);  

        // Вычисляем положение ракеты для следующего шага времени
        updateCoordinates(current_pos, vx, vy, vz, dt);
    }

    // Выводим результаты
    std::cout << std::setw(10) << "t (с)"
              << std::setw(15) << "x (м)"
              << std::setw(15) << "y (м)"
              << std::setw(15) << "z (м)" << std::endl;
    std::cout << std::string(55, '-') << std::endl;

    std::cout << std::fixed << std::setprecision(2);

    for (size_t i = 0; i < traj.size(); ++i) {
        std::cout << std::setw(10) << times[i]
                  << std::setw(15) << traj[i].x
                  << std::setw(15) << traj[i].y
                  << std::setw(15) << traj[i].z << std::endl;
    }

    // Проверка корректности расчёта (сравнение последней точки с аналитической формулой x = vx * t)
    if (!traj.empty()) {
        double last_t = times.back();
        std::cout << std::string(55, '-') << std::endl;
        std::cout << "Проверка в конечный момент t = " << last_t << " с:" << std::endl;
        std::cout << "Расчётное X = " << traj.back().x 
                  << " м | Аналитическое (vx * t) = " << vx * last_t << " м" << std::endl;
    }

    return 0;
}
