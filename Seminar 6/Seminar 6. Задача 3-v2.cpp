#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>

// ============================================================================
// 1. СТРУКТУРА ДАННЫХ ТЕЛЕМЕТРИИ
// ============================================================================
// Хранит один снимок параметров полёта; записывается в бинарный файл целиком
struct TelemetryData {
    double time;     // время замера, с
    double altitude; // высота полёта, м
    double speed;    // скорость ЛА, м/с
    double heading;  // курс (азимут), градусы
    double fuel;     // остаток топлива, кг
};

// ============================================================================
// 2. КЛАСС ЛОГИРОВАНИЯ ТЕЛЕМЕТРИИ (TelemetryLogger)
// ============================================================================
class TelemetryLogger {
private:
    // --- Приватные поля (инкапсуляция: защищены от случайного изменения извне) ---
    std::string base_name;                  // базовый префикс имени файла (например, "telemetry")
    int file_index;                         // порядковый номер текущего файла (1, 2, 3...)
    size_t max_records_per_file;            // лимит записей в одном файле до ротации
    size_t current_records;                 // счётчик уже записанных структур в текущий файл
    std::string current_filename;           // актуальное имя файла (например, "telemetry_001.bin")
    std::vector<std::string> created_files; // список всех созданных за сеанс файлов

    // --- Приватный вспомогательный метод ---
    // Формирует имя файла с ведущими нулями: telemetry_001.bin, telemetry_002.bin и т.д.
    std::string buildFilename(int index) const {
        std::ostringstream oss;
        oss << base_name << "_" << std::setw(3) << std::setfill('0') << index << ".bin";
        return oss.str();
    }

public:
    // --- Конструктор ---
    // Инициализирует логгер, создаёт первый пустой бинарный файл и регистрирует его в списке
    TelemetryLogger(const std::string& base = "telemetry", size_t max_records = 1000)
        : base_name(base), file_index(1), max_records_per_file(max_records), current_records(0) {
        current_filename = buildFilename(file_index);

        // Открываем с флагом trunc, чтобы очистить файл при старте нового сеанса
        std::ofstream clear_file(current_filename, std::ios::binary | std::ios::trunc);
        created_files.push_back(current_filename);
    }

    // --- Метод записи одной записи в бинарный файл ---
    bool logData(double time, double altitude, double speed, double heading, double fuel) {
        // 1. Проверяем, не заполнен ли текущий файл до лимита
        rotateFileIfNeeded();

        // 2. Открываем файл в бинарном режиме с дозаписью в конец (app)
        std::ofstream fout(current_filename, std::ios::binary | std::ios::app);
        if (!fout.is_open()) {
            std::cerr << "Ошибка открытия бинарного файла для записи: " << current_filename << std::endl;
            return false;
        }

        // 3. Упаковываем входные параметры в структуру и записываем её сырые байты на диск
        TelemetryData record{time, altitude, speed, heading, fuel};
        fout.write(reinterpret_cast<const char*>(&record), sizeof(TelemetryData));
        fout.close();

        // 4. Увеличиваем счётчик записей в текущем файле
        current_records++;
        return true;
    }

    // --- Метод ротации файлов ---
    // Если текущий файл достиг лимита записей, создаёт следующий по номеру файл
    void rotateFileIfNeeded() {
        if (current_records >= max_records_per_file) {
            file_index++;
            current_filename = buildFilename(file_index);
            current_records = 0;

            // Создаём новый пустой файл и запоминаем его имя для итоговой сводки
            std::ofstream clear_file(current_filename, std::ios::binary | std::ios::trunc);
            created_files.push_back(current_filename);
        }
    }

    // --- Метод чтения данных из бинарного файла ---
    // Возвращает вектор всех считанных структур TelemetryData
    std::vector<TelemetryData> readLogFile(const std::string& filename) {
        std::vector<TelemetryData> records;

        // Открываем файл строго в бинарном режиме
        std::ifstream fin(filename, std::ios::binary);
        if (!fin.is_open()) {
            std::cerr << "Ошибка открытия бинарного файла для чтения: " << filename << std::endl;
            return records;
        }

        TelemetryData record;
        // Считываем из файла ровно по sizeof(TelemetryData) байт за одну итерацию
        while (fin.read(reinterpret_cast<char*>(&record), sizeof(TelemetryData))) {
            records.push_back(record);
        }

        fin.close();
        return records;
    }

    // --- Метод вывода сводной статистики (const — не изменяет поля объекта) ---
    void printLogSummary() const {
        std::cout << "=== Сводка логирования телеметрии ===" << std::endl;
        std::cout << "Всего создано файлов: " << created_files.size() << std::endl;

        for (const auto& fname : created_files) {
            // Флаг ate ставит курсор в конец файла, чтобы через tellg() узнать размер в байтах
            std::ifstream fin(fname, std::ios::binary | std::ios::ate);
            size_t file_size = fin.is_open() ? static_cast<size_t>(fin.tellg()) : 0;
            size_t count = file_size / sizeof(TelemetryData);

            std::cout << "Файл: " << fname
                      << " | Записей: " << count
                      << " | Размер: " << file_size << " байт" << std::endl;
        }
    }
};

// ============================================================================
// 3. ТОЧКА ВХОДА В ПРОГРАММУ (ТЕСТИРОВАНИЕ)
// ============================================================================
int main() {
    // Шаг 1. Создаём логгер (автоматически подготовит файл telemetry_001.bin)
    TelemetryLogger logger("telemetry", 100);

    // Шаг 2. Записываем входные данные телеметрии из условия задачи
    logger.logData(0.0, 100.0, 25.0, 45.0, 80.0);
    logger.logData(1.0, 105.0, 27.0, 46.0, 79.5);
    logger.logData(2.0, 110.0, 29.0, 47.0, 79.0);

    // Шаг 3. Выводим сводную информацию по созданному бинарному файлу
    logger.printLogSummary();

    // Шаг 4. Считываем структуры обратно из файла и проверяем корректность данных
    std::cout << "\nЧтение из telemetry_001.bin:" << std::endl;
    std::cout << std::fixed << std::setprecision(1);

    auto records = logger.readLogFile("telemetry_001.bin");
    for (const auto& r : records) {
        std::cout << "Time: " << r.time
                  << ", Altitude: " << r.altitude
                  << ", Speed: " << r.speed
                  << ", Heading: " << r.heading
                  << ", Fuel: " << r.fuel << std::endl;
    }

    return 0;
}
