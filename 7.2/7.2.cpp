#include <iostream>
#include <string>
#include <regex>
#include <fcntl.h>
#include <io.h>

int main() {
    if (_setmode(_fileno(stdout), _O_U16TEXT) == -1) {}
    if (_setmode(_fileno(stdin), _O_U16TEXT) == -1) {}

    // ---------- Задания 1-2: проверка имени ----------
    std::wcout << L"Введите своё имя: ";
    std::wstring name;
    std::getline(std::wcin, name);

    // Имя: от 2 до 32 символов, первая — заглавная буква, остальные — буквы
    // [A-ZА-ЯЁ] — заглавные латинские и русские
    // [a-zа-яё]  — строчные латинские и русские
    std::wregex nameRegex(L"^[A-ZА-ЯЁ][a-zа-яё]{1,31}$");

    if (std::regex_match(name, nameRegex)) {
        std::wcout << L"Имя корректное: " << name << std::endl;
    }
    else {
        std::wcout << L"Имя НЕКОРРЕКТНОЕ!" << std::endl;
    }

    // ---------- Задания 3-4: поиск e-mail ----------
    std::wstring text =
        L"Свяжитесь с нами: support@example.com или admin@company.org. "
        L"Личный адрес: john.doe123@mail.ru. "
        L"Ещё один: test_user@sub.domain.net. "
        L"Не email: @@@ и просто текст.";

    std::wcout << L"\nИсходный текст:\n" << text << std::endl;

    // Email: локальная часть (буквы, цифры, . _ % + -) @ домен (буквы, цифры, дефис) . зона (2+ букв)
    std::wregex emailRegex(L"[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\\.[A-Za-z]{2,}");

    std::wcout << L"\nНайденные e-mail адреса:" << std::endl;

    auto begin = std::wsregex_iterator(text.begin(), text.end(), emailRegex);
    auto end = std::wsregex_iterator();

    int count = 0;
    for (auto it = begin; it != end; ++it) {
        ++count;
        std::wcout << count << L") " << (*it)[0] << std::endl;
    }

    if (count == 0) {
        std::wcout << L"E-mail адреса не найдены" << std::endl;
    }

    return 0;
}