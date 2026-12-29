#include <iostream>
#include <string>
#include <fcntl.h>
#include <io.h>

int main() {
    if (_setmode(_fileno(stdout), _O_U16TEXT) == -1) {}
    if (_setmode(_fileno(stdin), _O_U16TEXT) == -1) {}

    // 1. Ввод строки
    std::wcout << L"Введите строку: ";
    std::wstring str;
    std::getline(std::wcin, str);

    // 2. Подстрока от 2-го до 4-го символа включительно
    //    Индексация с 0: 2-й символ — индекс 1, 4-й символ — индекс 3
    //    substr(позиция, длина) = substr(1, 3) -> символы с индексами 1, 2, 3
    if (str.length() >= 4) {
        std::wstring sub = str.substr(1, 3);
        std::wcout << L"Подстрока со 2-го по 4-й символ: " << sub << std::endl;
    }
    else {
        std::wcout << L"Строка слишком короткая для подстроки со 2-го по 4-й символ" << std::endl;
    }

    // 3. Поиск первого вхождения строки "a"
    size_t pos = str.find(L"a");
    if (pos != std::wstring::npos) {
        std::wcout << L"Индекс первого вхождения 'a': " << pos << std::endl;
    }
    else {
        std::wcout << L"Символа a не найдено" << std::endl;
    }

    return 0;
}