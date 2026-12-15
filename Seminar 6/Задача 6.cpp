#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

// Класс для фильтрации некорректных телеметрических данных из CSV-файла
class TelemetryFilter {
private:
    // Приватные поля (инкапсуляция: таблица данных и статистика скрыты от прямого доступа)
    std::vector<std::vector<std::string>> data; // таблица строк CSV (без заголовка)
    std::string header;                         // первая строка файла с названиями столбцов
    size_t initial_count;                       // исходное количество записей до фильтрации
    size_t removed_count;                       // количество удалённых некорректных записей

public:
    // Конструктор: инициализирует счётчики записей нулями
    TelemetryFilter() : initial_count(0), removed_count(0) {}

    // Загрузка телеметрических данных из CSV-файла
    bool loadFromCSV(const std::string& filename) {
        std::ifstream fin(filename); // открываем файл для чтения
        if (!fin.is_open()) {
            std::cerr << "Ошибка открытия файла для чтения: " << filename << std::endl;
            return false;
        }

        data.clear();
        initial_count = 0;
        removed_count = 0;

        // Считываем первую строку-заголовок отдельно
        if (!std::getline(fin, header)) {
            fin.close();
            return false;
        }

        std::string line;
        // Построчно читаем данные и разбиваем каждую строку по запятым
        while (std::getline(fin, line)) {
            if (line.empty()) continue;

            std::vector<std::string> row;
            std::stringstream ss(line);
            std::string cell;

            while (std::getline(ss, cell, ',')) {
                row.push_back(cell); // сохраняем отдельную ячейку в текущую строку
            }

            if (row.size() >= 5) {
                data.push_back(row); // добавляем строку в общую таблицу
            }
        }

        initial_count = data.size(); // запоминаем исходное число строк
        fin.close();
        return true;
    }

    // Фильтрация записей с помощью лямбда-функций и идиомы erase-remove_if
    void filterData() {
        // Лямбда-функции проверки допустимых границ из условия задачи
        auto isValidAltitude = [](double alt) { return alt >= 0.0 && alt <= 20000.0; };
        auto isValidSpeed = [](double speed) { return speed >= 0.0 && speed <= 500.0; };

        // Перемещаем все некорректные записи в конец вектора
        auto new_end = std::remove_if(data.begin(), data.end(),
            [&](const std::vector<std::string>& row) {
                double altitude = std::stod(row[1]); // второй столбец: высота
                double speed = std::stod(row[2]);    // третий столбец: скорость

                // Возвращаем true, если запись нужно удалить (высота или скорость вне нормы)
                return !isValidAltitude(altitude) || !isValidSpeed(speed);
            });

        // Подсчитываем количество удаляемых элементов и физически очищаем их из вектора
        removed_count = std::distance(new_end, data.end());
        data.erase(new_end, data.end());
    }

    // Сохранение отфильтрованных данных в новый CSV-файл
    bool saveToCSV(const std::string& filename) {
        std::ofstream fout(filename); // открываем выходной файл для записи
        if (!fout.is_open()) {
            std::cerr << "Ошибка открытия файла для записи: " << filename << std::endl;
            return false;
        }

        // Записываем заголовок таблицы
        if (!header.empty()) {
            fout << header << "\n";
        }

        // Записываем оставшиеся валидные строки, объединяя ячейки через запятую
        for (const auto& row : data) {
            for (size_t i = 0; i < row.size(); ++i) {
                fout << row[i];
                if (i + 1 < row.size()) {
                    fout << ",";
                }
            }
            fout << "\n";
        }

        fout.close();
        return true;
    }

    // Вывод статистики по результатам фильтрации (const — не меняет состояние объекта)
    void printFilteredStats() const {
        std::cout << "Статистика фильтрации телеметрии:" << std::endl;
        std::cout << "Исходных записей: " << initial_count << std::endl;
        std::cout << "Удалено некорректных записей: " << removed_count << std::endl;
        std::cout << "Осталось корректных записей: " << data.size() << std::endl;

        std::cout << "\nОчищенные данные:" << std::endl;
        if (!header.empty()) {
            std::cout << header << std::endl;
        }
        for (const auto& row : data) {
            for (size_t i = 0; i < row.size(); ++i) {
                std::cout << row[i] << (i + 1 < row.size() ? "," : "");
            }
            std::cout << std::endl;
        }
    }
};

// Главная функция: тестирование фильтрации CSV-файла
int main() {
    // Создаём исходный файл telemetry.csv со входными данными из примера
    {
        std::ofstream init_file("telemetry.csv");
        init_file << "time,altitude,speed,heading,fuel\n"
                  << "0,1000,250,45,80\n"
                  << "1,1050,255,46,79\n"
                  << "2,-50,260,47,78\n"
                  << "3,1100,1000,48,77\n"
                  << "4,1150,265,49,76\n";
    }

    TelemetryFilter filter; // создаём объект фильтра

    // Загружаем данные, фильтруем их и сохраняем в новый файл
    if (filter.loadFromCSV("telemetry.csv")) {
        filter.filterData();
        filter.saveToCSV("telemetry_filtered.csv");
        filter.printFilteredStats();
    }

    return 0;
}
