#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <iomanip>

// Структура для хранения параметров одной цели наведения
struct Target {
    int id;
    std::string name;
    double x, y, z;
    double priority;
    double distance;
};

// Класс для управления целями системы наведения и работы с файлом
class TargetManager {
private: // закрытая секция: имя файла и список целей защищены от прямого доступа
    std::string filename;
    std::vector<Target> targets;

public: // открытый интерфейс класса
    // Конструктор с именем файла по умолчанию targets.txt
    TargetManager(const std::string& filename = "targets.txt") : filename(filename) {}

    // Добавление новой цели в систему
    void addTarget(int id, const std::string& name, double x, double y, double z,
                   double priority, double distance) {
        targets.push_back({id, name, x, y, z, priority, distance});
    }

    // Удаление цели по её ID (возвращает true, если цель найдена и удалена)
    bool removeTarget(int target_id) {
        auto it = std::remove_if(targets.begin(), targets.end(), [target_id](const Target& t) {
            return t.id == target_id;
        });

        if (it != targets.end()) {
            targets.erase(it, targets.end());
            return true;
        }
        return false;
    }

    // Сохранение списка целей в текстовый файл
    void saveTargetsToFile() {
        std::ofstream fout(filename);
        if (!fout.is_open()) {
            std::cerr << "Ошибка открытия файла для записи: " << filename << std::endl;
            return;
        }

        fout << std::fixed << std::setprecision(1);
        for (const auto& t : targets) {
            fout << t.id << ","
                 << t.name << ","
                 << t.x << ","
                 << t.y << ","
                 << t.z << ","
                 << t.priority << ","
                 << t.distance << "\n";
        }
        fout.close();
    }

    // Загрузка списка целей из текстового файла
    void loadTargetsFromFile() {
        std::ifstream fin(filename);
        if (!fin.is_open()) {
            std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
            return;
        }

        targets.clear();
        std::string line;

        while (std::getline(fin, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string item;
            Target t;

            std::getline(ss, item, ','); t.id = std::stoi(item);
            std::getline(ss, t.name, ',');
            std::getline(ss, item, ','); t.x = std::stod(item);
            std::getline(ss, item, ','); t.y = std::stod(item);
            std::getline(ss, item, ','); t.z = std::stod(item);
            std::getline(ss, item, ','); t.priority = std::stod(item);
            std::getline(ss, item, ','); t.distance = std::stod(item);

            targets.push_back(t);
        }
        fin.close();
    }

    // Получение списка целей с приоритетом не ниже заданного
    std::vector<Target> getHighPriorityTargets(double min_priority) {
        std::vector<Target> result;
        for (const auto& t : targets) {
            if (t.priority >= min_priority) {
                result.push_back(t);
            }
        }
        return result;
    }

    // Сортировка целей по возрастанию дистанции
    void sortByDistance() {
        std::sort(targets.begin(), targets.end(), [](const Target& a, const Target& b) {
            return a.distance < b.distance;
        });
    }

    // Вывод всех целей в системе в формате из примера
    void printTargets() const {
        std::cout << "Цели в системе:" << std::endl;
        std::cout << std::fixed << std::setprecision(1);
        for (const auto& t : targets) {
            std::cout << "ID: " << t.id << ", " << t.name
                      << ", Position: (" << t.x << ", " << t.y << ", " << t.z << ")"
                      << ", Priority: " << t.priority
                      << ", Distance: " << t.distance << std::endl;
        }
    }
};

int main() {
    // Создаём исходный файл targets.txt со входными данными из примера
    {
        std::ofstream init_file("targets.txt");
        init_file << "1,Name1,100.5,200.3,50.0,0.8,1500.0\n"
                  << "2,Name2,150.2,180.7,300.0,0.9,2000.0\n"
                  << "3,Name3,50.0,50.0,10.0,0.1,500.0\n";
    }

    TargetManager manager("targets.txt");

    // Загружаем цели из файла
    manager.loadTargetsFromFile();

    // Добавляем новую цель (ID: 4) и выводим список
    manager.addTarget(4, "Name4", 200.0, 100.0, 20.0, 0.7, 1800.0);
    manager.printTargets();

    // Сохраняем обновлённый список обратно в файл
    manager.saveTargetsToFile();

    // Демонстрация фильтрации высокоприоритетных целей (>= 0.8)
    std::cout << "\nВысокоприоритетные цели (Priority >= 0.8):" << std::endl;
    auto highPriority = manager.getHighPriorityTargets(0.8);
    for (const auto& t : highPriority) {
        std::cout << "ID: " << t.id << " (" << t.name << ") - Priority: " << t.priority << std::endl;
    }

    // Демонстрация сортировки по дистанции и удаления цели
    manager.sortByDistance();
    manager.removeTarget(3);
    std::cout << "\nПосле сортировки по дистанции и удаления ID 3:" << std::endl;
    manager.printTargets();

    return 0;
}
