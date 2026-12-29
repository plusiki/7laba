#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <fcntl.h>
#include <io.h>

// 3. Функция вывода вектора
void printVector(const std::vector<float>& v) {
    std::wcout << L"Вектор: [ ";
    for (float x : v) {
        std::wcout << x << L" ";
    }
    std::wcout << L"]" << std::endl;
}

// 9. Класс Settings
class Settings {
private:
    // 14. Поле Map теперь статическое
    static std::map<std::string, std::string> data;

public:
    // 10/14. Функция Add — статическая
    static void Add(const std::string& key, const std::string& value) {
        data[key] = value;
    }

    // 11/14. Функция Get — статическая
    static std::string Get(const std::string& key) {
        auto it = data.find(key);
        if (it != data.end()) {
            return it->second;
        }
        return "";
    }

    // 12/14. Функция Print — статическая
    static void Print() {
        std::wcout << L"=== Настройки ===" << std::endl;
        for (const auto& pair : data) {
            std::wcout << pair.first.c_str() << L" = " << pair.second.c_str() << std::endl;
        }
        std::wcout << L"=================" << std::endl;
    }
};

// Определение статического поля вне класса
std::map<std::string, std::string> Settings::data;

int main() {
    if (_setmode(_fileno(stdout), _O_U16TEXT) == -1) {}
    if (_setmode(_fileno(stdin), _O_U16TEXT) == -1) {}

    // ---------- Задания 1-8: вектор ----------
    // 1. Пустой вектор с типом float
    std::vector<float> v;

    // 2. Добавляем 5 элементов
    v.push_back(1.1f);
    v.push_back(2.2f);
    v.push_back(3.3f);
    v.push_back(4.4f);
    v.push_back(5.5f);

    // 4. Вызываем функцию вывода
    printVector(v);

    // 5. Вставляем элемент между 3 и 4 элементами (индексы 2 и 3)
    //    insert(позиция, значение) — позиция 3 означает «перед элементом с индексом 3»
    v.insert(v.begin() + 3, 9.9f);

    // 6. Проверяем
    std::wcout << L"После вставки 9.9 между 3-м и 4-м:" << std::endl;
    printVector(v);

    // 7. Удаляем последний элемент
    v.pop_back();

    // 8. Проверяем
    std::wcout << L"После удаления последнего элемента:" << std::endl;
    printVector(v);

    // ---------- Задания 13: проверка класса Settings (до статики) ----------
    // Закомментировано согласно п.15
    /*
    Settings settings;
    settings.Add("volume", "80");
    settings.Add("language", "ru");
    settings.Add("theme", "dark");

    std::wcout << L"\nЯзык: " << settings.Get("language").c_str() << std::endl;
    std::wcout << L"Несуществующий ключ: '" << settings.Get("unknown").c_str() << L"'" << std::endl;

    settings.Print();
    */

    // ---------- Задание 15: проверка статического класса ----------
    std::wcout << L"\n--- Статический Settings ---" << std::endl;

    Settings::Add("volume", "80");
    Settings::Add("language", "ru");
    Settings::Add("theme", "dark");

    std::wcout << L"Язык: " << Settings::Get("language").c_str() << std::endl;
    std::wcout << L"Несуществующий ключ: '" << Settings::Get("unknown").c_str() << L"'" << std::endl;

    Settings::Print();

    return 0;
}