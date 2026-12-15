#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>

// Структура для хранения одной точки траектории
struct TrajectoryPoint {
    double time;
    double x, y, z;
    double speed;
};

// Класс для записи, загрузки и анализа траектории движения ЛА
class TrajectoryLogger {
private: // закрытая секция: имя файла и массив точек защищены от прямого доступа
    std::string filename;
    std::vector<TrajectoryPoint> points;

public: // открытый интерфейс класса
    // Конструктор принимает имя файла для работы
    TrajectoryLogger(const std::string& filename) : filename(filename) {}

    // Добавление новой точки в вектор траектории
    void addPoint(double x, double y, double z, double speed, double time) {
        points.push_back({time, x, y, z, speed});
    }

    // Сохранение всех точек в CSV-файл
    bool saveToCSV() {
        std::ofstream fout(filename); // открываем поток для записи в файл
        if (!fout.is_open()) {
            std::cerr << "Ошибка открытия файла для записи: " << filename << std::endl;
            return false;
        }

        // Записываем строку заголовков столбцов
        fout << "time,x,y,z,speed\n";

        // Записываем значения с одним знаком после запятой (как в примере)
        fout << std::fixed << std::setprecision(1);
        for (const auto& pt : points) {
            fout << pt.time << ","
                 << pt.x << ","
                 << pt.y << ","
                 << pt.z << ","
                 << pt.speed << "\n";
        }

        fout.close(); // закрываем файл
        return true;
    }

    // Загрузка точек из CSV-файла в память
    bool loadFromCSV() {
        std::ifstream fin(filename); // открываем поток для чтения из файла
        if (!fin.is_open()) {
            std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
            return false;
        }

        points.clear(); // очищаем старые данные перед загрузкой
        std::string line;
        std::getline(fin, line); // пропускаем первую строку (заголовок time,x,y,z,speed)

        // Построчно считываем данные и разбираем значения, разделённые запятыми
        while (std::getline(fin, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string item;
            TrajectoryPoint pt;

            std::getline(ss, item, ','); pt.time = std::stod(item);
            std::getline(ss, item, ','); pt.x = std::stod(item);
            std::getline(ss, item, ','); pt.y = std::stod(item);
            std::getline(ss, item, ','); pt.z = std::stod(item);
            std::getline(ss, item, ','); pt.speed = std::stod(item);

            points.push_back(pt);
        }

        fin.close();
        return true;
    }

    // Расчёт суммарного пройденного расстояния в 3D-пространстве
    double calculateTotalDistance() {
        double totalDist = 0.0;
        for (size_t i = 1; i < points.size(); ++i) {
            double dx = points[i].x - points[i - 1].x;
            double dy = points[i].y - points[i - 1].y;
            double dz = points[i].z - points[i - 1].z;
            totalDist += std::sqrt(dx * dx + dy * dy + dz * dz);
        }
        return totalDist;
    }

    // Поиск максимальной скорости на маршруте
    double findMaxSpeed() {
        if (points.empty()) return 0.0;
        double maxSpeed = points[0].speed;
        for (const auto& pt : points) {
            if (pt.speed > maxSpeed) {
                maxSpeed = pt.speed;
            }
        }
        return maxSpeed;
    }

    // Вывод статистики по траектории (const — не меняет состояние объекта)
    void printStatistics() const {
        std::cout << "Количество точек: " << points.size() << std::endl;
        if (!points.empty()) {
            std::cout << "Время полёта: " << points.back().time - points.front().time << " с" << std::endl;
        }
    }
};

int main() {
    // Создаём объект логгера с именем выходного файла
    TrajectoryLogger logger("trajectory.csv");

    // Добавляем точки из входных данных задачи
    logger.addPoint(10.5, 20.3, 100.0, 25.0, 0.0);
    logger.addPoint(15.2, 25.1, 105.0, 27.5, 1.5);
    logger.addPoint(20.8, 30.7, 110.0, 30.0, 3.0);

    // Сохраняем траекторию в CSV-файл
    if (logger.saveToCSV()) {
        std::cout << "Данные успешно записаны в trajectory.csv\n\n";
    }

    // Загружаем данные обратно из файла для проверки чтения
    TrajectoryLogger reader("trajectory.csv");
    if (reader.loadFromCSV()) {
        std::cout << "=== Статистика загруженной траектории ===\n";
        reader.printStatistics();
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Общее расстояние: " << reader.calculateTotalDistance() << " м\n";
        std::cout << "Максимальная скорость: " << reader.findMaxSpeed() << " м/с\n";
    }

    return 0;
}
