#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>

// ============================================================================
// 1. СТРУКТУРА ТОЧКИ МАРШРУТА (Waypoint)
// ============================================================================
// Описывает одну контрольную точку (пункт маршрута) в 3D-пространстве
struct Waypoint {
    int id;                  // порядковый идентификатор точки
    double x, y, z;          // координаты точки в пространстве, м
    double speed;            // заданная скорость прохождения точки, м/с
    std::string description; // текстовое название/описание точки (например, "Start")
};

// ============================================================================
// 2. КЛАСС УПРАВЛЕНИЯ ТОЧКАМИ МАРШРУТА (WaypointManager)
// ============================================================================
class WaypointManager {
private:
    // --- Приватные поля (инкапсуляция: защищены от прямого изменения извне) ---
    std::string filename;            // имя файла маршрута (по умолчанию "waypoints.txt")
    std::vector<Waypoint> waypoints; // список всех загруженных/добавленных точек маршрута
    size_t current_index;            // индекс текущей активной точки маршрута

public:
    // --- Конструктор ---
    // Инициализирует имя файла и устанавливает указатель текущей точки на начало (индекс 0)
    WaypointManager(const std::string& file = "waypoints.txt")
        : filename(file), current_index(0) {}

    // --- Метод добавления новой точки в конец маршрута ---
    void addWaypoint(int id, double x, double y, double z,
                     double speed, const std::string& desc) {
        waypoints.push_back({id, x, y, z, speed, desc});
    }

    // --- Метод сохранения маршрута в текстовый файл ---
    bool saveRoute() {
        std::ofstream fout(filename);
        if (!fout.is_open()) {
            std::cerr << "Ошибка открытия файла для записи: " << filename << std::endl;
            return false;
        }

        // Записываем каждую точку в формате: id,x,y,z,speed,description
        fout << std::fixed << std::setprecision(1);
        for (const auto& wp : waypoints) {
            fout << wp.id << ","
                 << wp.x << ","
                 << wp.y << ","
                 << wp.z << ","
                 << wp.speed << ","
                 << wp.description << "\n";
        }

        fout.close();
        return true;
    }

    // --- Метод загрузки маршрута из текстового файла ---
    bool loadRoute() {
        std::ifstream fin(filename);
        if (!fin.is_open()) {
            std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
            return false;
        }

        waypoints.clear();
        current_index = 0; // сбрасываем прогресс прохождения маршрута при новой загрузке
        std::string line;

        // Построчно считываем файл и разбираем поля через разделитель ','
        while (std::getline(fin, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string item;
            Waypoint wp;

            std::getline(ss, item, ','); wp.id = std::stoi(item);
            std::getline(ss, item, ','); wp.x = std::stod(item);
            std::getline(ss, item, ','); wp.y = std::stod(item);
            std::getline(ss, item, ','); wp.z = std::stod(item);
            std::getline(ss, item, ','); wp.speed = std::stod(item);
            std::getline(ss, wp.description); // остаток строки — название точки

            waypoints.push_back(wp);
        }

        fin.close();
        return true;
    }

    // --- Метод расчёта общей протяжённости маршрута в 3D ---
    double calculateTotalDistance() {
        double total = 0.0;
        // Суммируем расстояния между каждой парой соседних точек
        for (size_t i = 1; i < waypoints.size(); ++i) {
            double dx = waypoints[i].x - waypoints[i - 1].x;
            double dy = waypoints[i].y - waypoints[i - 1].y;
            double dz = waypoints[i].z - waypoints[i - 1].z;
            total += std::sqrt(dx * dx + dy * dy + dz * dz);
        }
        return total;
    }

    // --- Метод получения следующей точки маршрута ---
    Waypoint getNextWaypoint() {
        if (waypoints.empty()) {
            return {0, 0.0, 0.0, 0.0, 0.0, "Empty"};
        }
        // Если есть следующая точка после текущей — возвращаем её, иначе последнюю
        if (current_index + 1 < waypoints.size()) {
            return waypoints[current_index + 1];
        }
        return waypoints.back();
    }

    // --- Метод проверки достижения текущей точки маршрута ---
    // Если аппарат находится в пределах радиуса захвата (по умолчанию 10 м), переключаемся на следующую точку
    bool checkWaypointReached(double x, double y, double z) {
        if (current_index >= waypoints.size()) {
            return false;
        }

        const Waypoint& target = waypoints[current_index];
        double dx = x - target.x;
        double dy = y - target.y;
        double dz = z - target.z;
        double dist = std::sqrt(dx * dx + dy * dy + dz * dz);

        const double arrival_radius = 10.0; // допустимый радиус прохождения точки, м
        if (dist <= arrival_radius) {
            if (current_index + 1 < waypoints.size()) {
                current_index++; // переходим к следующей точке маршрута
            }
            return true;
        }
        return false;
    }

    // --- Вспомогательный метод вывода сводки по маршруту (как в примере на слайде) ---
    void printRouteStatus() {
        std::cout << "Маршрут загружен: " << waypoints.size() << " точек" << std::endl;
        std::cout << std::fixed << std::setprecision(1);
        std::cout << "Общее расстояние: " << calculateTotalDistance() << " метров" << std::endl;

        if (!waypoints.empty()) {
            const Waypoint& curr = waypoints[current_index];
            Waypoint next = getNextWaypoint();

            std::cout << "Текущая точка: " << curr.description
                      << " (" << curr.x << ", " << curr.y << ", " << curr.z << ")" << std::endl;
            std::cout << "Следующая точка: " << next.description
                      << " (" << next.x << ", " << next.y << ", " << next.z << ")" << std::endl;
        }
    }
};

// ============================================================================
// 3. ТОЧКА ВХОДА В ПРОГРАММУ (ТЕСТИРОВАНИЕ)
// ============================================================================
int main() {
    // Шаг 1. Создаём исходный файл waypoints.txt со входными данными из примера
    {
        std::ofstream init_file("waypoints.txt");
        init_file << "1,0.0,0.0,100.0,25.0,Start\n"
                  << "2,100.0,50.0,150.0,30.0,CheckpointA\n"
                  << "3,200.0,100.0,200.0,35.0,CheckpointB\n";
    }

    // Шаг 2. Загружаем маршрут через WaypointManager и выводим расчётные данные
    WaypointManager manager("waypoints.txt");
    if (manager.loadRoute()) {
        manager.printRouteStatus();
    }

    // Шаг 3. Проверяем имитацию пролёта через точку Start (0, 0, 100)
    std::cout << "\n--- Проверка прохождения точки Start ---" << std::endl;
    if (manager.checkWaypointReached(2.0, 1.0, 101.0)) {
        std::cout << "Точка достигнута! Переключение маршрута:" << std::endl;
        manager.printRouteStatus();
    }

    return 0;
}
