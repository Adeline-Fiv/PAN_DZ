#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <iomanip>

// Класс для загрузки, расчёта дистанции и сортировки точек маршрута ЛА
class WaypointSorter {
private:
    // Приватная структура: скрыта внутри класса и доступна только его методам
    struct Waypoint {
        int id;           // идентификатор точки
        double x, y, z;   // координаты точки, м
        std::string name; // название точки (например, "CheckpointA")
        double distance;  // рассчитанное расстояние от текущей позиции ЛА, м
    };

    std::vector<Waypoint> waypoints; // список точек маршрута (инкапсулирован в private)

public:
    // Загрузка точек маршрута из текстового файла
    bool loadWaypoints(const std::string& filename) {
        std::ifstream fin(filename); // открываем файл для чтения
        if (!fin.is_open()) {
            std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
            return false;
        }

        waypoints.clear();
        std::string line;

        // Построчно считываем файл и разбиваем каждую строку по запятым
        while (std::getline(fin, line)) {
            if (line.empty()) continue;

            std::stringstream ss(line);
            std::string item;
            Waypoint wp;

            std::getline(ss, item, ','); wp.id = std::stoi(item);
            std::getline(ss, item, ','); wp.x = std::stod(item);
            std::getline(ss, item, ','); wp.y = std::stod(item);
            std::getline(ss, item, ','); wp.z = std::stod(item);
            std::getline(ss, wp.name);   // остаток строки — имя контрольной точки
            wp.distance = 0.0;           // начальное расстояние до расчёта

            waypoints.push_back(wp); // добавляем точку в вектор
        }

        fin.close();
        return true;
    }

    // Расчёт 3D-расстояния от текущей позиции ЛА до каждой точки маршрута
    void calculateDistances(double current_x, double current_y, double current_z) {
        for (auto& wp : waypoints) {
            double dx = wp.x - current_x;
            double dy = wp.y - current_y;
            double dz = wp.z - current_z;
            wp.distance = std::sqrt(dx * dx + dy * dy + dz * dz); // евклидово расстояние в 3D
        }
    }

    // Сортировка точек по возрастанию расстояния с помощью лямбда-функции
    void sortByDistance() {
        auto compareByDistance = [](const Waypoint& a, const Waypoint& b) {
            return a.distance < b.distance; // ближайшие точки ставятся в начало списка
        };

        std::sort(waypoints.begin(), waypoints.end(), compareByDistance);
    }

    // Сохранение отсортированного маршрута в новый текстовый файл
    void saveSortedWaypoints(const std::string& filename) {
        std::ofstream fout(filename); // открываем выходной файл для записи
        if (!fout.is_open()) {
            std::cerr << "Ошибка открытия файла для записи: " << filename << std::endl;
            return;
        }

        fout << std::fixed << std::setprecision(1);
        for (const auto& wp : waypoints) {
            fout << wp.id << ","
                 << wp.x << ","
                 << wp.y << ","
                 << wp.z << ","
                 << wp.name << ","
                 << wp.distance << "\n";
        }

        fout.close();
    }

    // Вывод отсортированных точек маршрута в консоль для проверки
    void printWaypoints() const {
        std::cout << "Отсортированные точки маршрута:" << std::endl;
        std::cout << std::fixed << std::setprecision(1);
        for (const auto& wp : waypoints) {
            std::cout << "ID: " << wp.id << " | " << wp.name
                      << " (" << wp.x << ", " << wp.y << ", " << wp.z << ")"
                      << " | Расстояние: " << wp.distance << " м" << std::endl;
        }
    }
};

// Главная функция: тестирование сортировки точек маршрута
int main() {
    // Создаём исходный файл waypoints.txt со входными данными из условия
    {
        std::ofstream init_file("waypoints.txt");
        init_file << "1,1000,500,2000,CheckpointA\n"
                  << "2,2000,1500,2500,CheckpointB\n"
                  << "3,500,1000,1500,CheckpointC\n"
                  << "4,3000,2000,3000,CheckpointD\n";
    }

    WaypointSorter sorter; // создаём объект сортировщика

    // Загружаем точки, считаем дистанцию от позиции (800, 600, 1800), сортируем и сохраняем
    if (sorter.loadWaypoints("waypoints.txt")) {
        sorter.calculateDistances(800.0, 600.0, 1800.0);
        sorter.sortByDistance();
        sorter.saveSortedWaypoints("waypoints_sorted.txt");
        sorter.printWaypoints();
    }

    return 0;
}
