#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <fcntl.h>
#include <io.h>

int main() {
    if (_setmode(_fileno(stdout), _O_U16TEXT) == -1) {}
    if (_setmode(_fileno(stdin), _O_U16TEXT) == -1) {}

    // ---------- Задания 1-3: длина окружности ----------
    std::wcout << L"Введите радиус окружности: ";
    double r;
    std::wcin >> r;
    std::wcin.ignore();  // очищаем буфер после ввода числа

    const double PI = 3.14159265358979323846;
    double length = 2 * PI * r;

    std::wcout << L"Длина окружности: " << length << std::endl;
    std::wcout << L"Округлённо до 3 знаков: "
        << std::fixed << std::setprecision(3) << length << std::endl;

    // ---------- Задания 4-8: работа с файлом ----------
    const std::string filename = "data.txt";

    std::wcout << L"\nВводите строки (read — прочитать, erase — очистить, exit — выход):" << std::endl;

    // Бесконечный цикл
    while (true) {
        std::wcout << L"> ";
        std::wstring input;
        std::getline(std::wcin, input);

        // 8. exit — выход
        if (input == L"exit") {
            break;
        }

        // 6. read — вывод содержимого файла
        if (input == L"read") {
            std::ifstream in(filename);
            if (in.is_open()) {
                std::wcout << L"--- Содержимое файла ---" << std::endl;
                std::string line;
                while (std::getline(in, line)) {
                    // Выводим строку как широкую
                    std::wstring wline(line.begin(), line.end());
                    std::wcout << wline << std::endl;
                }
                std::wcout << L"--- Конец файла ---" << std::endl;
                in.close();
            }
            else {
                std::wcout << L"Файл ещё не создан или пуст" << std::endl;
            }
            continue;
        }

        // 7. erase — очистка файла
        if (input == L"erase") {
            std::ofstream out(filename, std::ios::trunc);
            out.close();
            std::wcout << L"Файл очищен" << std::endl;
            continue;
        }

        // 5. Обычная строка — дописываем в конец файла
        std::ofstream out(filename, std::ios::app);
        if (out.is_open()) {
            // Преобразуем wstring -> string для записи в файл
            std::string s(input.begin(), input.end());
            out << s << std::endl;
            out.close();
            std::wcout << L"Строка записана в файл" << std::endl;
        }
        else {
            std::wcout << L"Не удалось открыть файл для записи" << std::endl;
        }
    }

    std::wcout << L"Программа завершена." << std::endl;
    return 0;
}