#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <sstream>

// Вспомогательная структура для хранения границ проверки
struct ValidationRange {
    double min_val; // минимальное допустимое значение
    double max_val; // максимальное допустимое значение
};

// Класс системы валидации данных
class DataValidator {
private:
    // Приватные поля (инкапсуляция: правила и счётчики скрыты от прямого доступа)
    std::map<std::string, ValidationRange> rules; // словарь правил: параметр -> [min, max]
    std::vector<std::string> report_lines;        // накопленные строки отчёта
    int total_checks;                             // общее количество проверок
    int passed_checks;                            // количество успешных проверок

public:
    // Конструктор: инициализирует счётчики проверок нулями
    DataValidator() : total_checks(0), passed_checks(0) {}

    // Добавление или обновление правила валидации для указанного поля
    void addValidationRule(const std::string& field, double min, double max) {
        rules[field] = {min, max}; // сохраняем границы в словарь по ключу field
    }

    // Проверка координат (x, y, z) по заданным правилам
    bool validateCoordinates(double x, double y, double z) {
        total_checks++; // увеличиваем счётчик выполненных проверок
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1);

        // Проверяем высоту z, если для неё задано правило
        if (rules.count("z")) {
            double max_z = rules["z"].max_val;
            double min_z = rules["z"].min_val;

            if (z > max_z) {
                oss << "Координаты: ОШИБКА - высота " << z << " превышает максимум " << max_z;
                report_lines.push_back(oss.str()); // добавляем строку ошибки в отчёт
                return false;
            }
            if (z < min_z) {
                oss << "Координаты: ОШИБКА - высота " << z << " ниже минимума " << min_z;
                report_lines.push_back(oss.str());
                return false;
            }
        }

        // Проверяем координаты x и y, если для них заданы правила
        if (rules.count("x") && (x < rules["x"].min_val || x > rules["x"].max_val)) {
            oss << "Координаты: ОШИБКА - координата X=" << x << " вне допустимого диапазона";
            report_lines.push_back(oss.str());
            return false;
        }
        if (rules.count("y") && (y < rules["y"].min_val || y > rules["y"].max_val)) {
            oss << "Координаты: ОШИБКА - координата Y=" << y << " вне допустимого диапазона";
            report_lines.push_back(oss.str());
            return false;
        }

        passed_checks++; // увеличиваем счётчик успешных проверок
        oss << "Координаты: ОК (" << x << ", " << y << ", " << z << ")";
        report_lines.push_back(oss.str());
        return true;
    }

    // Проверка скорости по заданному правилу
    bool validateSpeed(double speed) {
        total_checks++;
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1);

        if (rules.count("speed")) {
            double max_s = rules["speed"].max_val;
            double min_s = rules["speed"].min_val;

            if (speed > max_s) {
                oss << "Скорость: ОШИБКА - скорость " << speed << " превышает максимум " << max_s;
                report_lines.push_back(oss.str());
                return false;
            }
            if (speed < min_s) {
                oss << "Скорость: ОШИБКА - скорость " << speed << " ниже минимума " << min_s;
                report_lines.push_back(oss.str());
                return false;
            }
        }

        passed_checks++;
        oss << "Скорость: ОК (" << speed << ")";
        report_lines.push_back(oss.str());
        return true;
    }

    // Проверка ускорения по заданному правилу
    bool validateAcceleration(double acceleration) {
        total_checks++;
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1);

        if (rules.count("acceleration")) {
            double max_a = rules["acceleration"].max_val;
            double min_a = rules["acceleration"].min_val;

            if (acceleration > max_a) {
                oss << "Ускорение: ОШИБКА - ускорение " << acceleration << " превышает максимум " << max_a;
                report_lines.push_back(oss.str());
                return false;
            }
            if (acceleration < min_a) {
                oss << "Ускорение: ОШИБКА - ускорение " << acceleration << " ниже минимума " << min_a;
                report_lines.push_back(oss.str());
                return false;
            }
        }

        passed_checks++;
        oss << "Ускорение: ОК (" << acceleration << ")";
        report_lines.push_back(oss.str());
        return true;
    }

    // Расчёт процента валидных данных (от 0 до 100%)
    double getValidationScore() {
        if (total_checks == 0) return 0.0; // защита от деления на ноль
        return (static_cast<double>(passed_checks) / total_checks) * 100.0;
    }

    // Запись отчёта в файл validation_report.txt и вывод в консоль
    void generateValidationReport() {
        std::ofstream fout("validation_report.txt"); // открываем файл для записи отчёта
        if (!fout.is_open()) {
            std::cerr << "Ошибка создания файла отчёта validation_report.txt" << std::endl;
            return;
        }

        fout << "Отчет валидации:\n";
        std::cout << "Отчет валидации:\n";

        // Записываем каждую накопленную строку проверки в файл и на экран
        for (const auto& line : report_lines) {
            fout << line << "\n";
            std::cout << line << "\n";
        }

        // Формируем и записываем итоговую строку с процентом валидных данных
        std::ostringstream summary;
        summary << "Общий результат: " << std::fixed << std::setprecision(0)
                << getValidationScore() << "% данных валидны";

        fout << summary.str() << "\n";
        std::cout << summary.str() << "\n";

        fout.close(); // закрываем файл
    }
};

// Главная функция: тестирование работы валидатора
int main() {
    DataValidator validator; // создаём объект валидатора

    // Задаём допустимые диапазоны значений (из условия задачи)
    validator.addValidationRule("z", 0.0, 5000.0);
    validator.addValidationRule("speed", 0.0, 300.0);
    validator.addValidationRule("acceleration", -20.0, 20.0);

    // Проверяем тестовые входные данные
    validator.validateCoordinates(5000.5, 3000.2, 10000.0);
    validator.validateSpeed(350.0);
    validator.validateAcceleration(25.0);

    // Сохраняем отчёт в validation_report.txt и выводим результат
    validator.generateValidationReport();

    return 0;
}
