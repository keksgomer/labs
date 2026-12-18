#include <iostream>
#include <string>
#include <unordered_set>
#include <codecvt>
#include <locale>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Функция для выделения уникальных слов из текста
unordered_set<string> getWords(const string& text) {
    unordered_set<string> words;

    // Преобразование UTF-8 для обработки русских букв
    wstring_convert<codecvt_utf8<char32_t>, char32_t> converter;
    u32string letters = converter.from_bytes(text);
    u32string word;

    letters += U' ';

    for (char32_t c : letters) {
        // Приведение букв к нижнему регистру
        if (c >= U'А' && c <= U'Я') {
            c += U'а' - U'А';
        } else if (c == U'Ё') {
            c = U'ё';
        } else if (c >= U'A' && c <= U'Z') {
            c += U'a' - U'A';
        }

        // Проверка, является ли символ буквой
        if ((c >= U'а' && c <= U'я') ||
            (c >= U'a' && c <= U'z') ||
            c == U'ё') {
            word += c;
        } else if (!word.empty()) {
            words.insert(converter.to_bytes(word));
            word.clear();
        }
    }

    return words;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    string text1, text2;

    cout << "Введите первый текст: ";
    getline(cin, text1);

    cout << "Введите второй текст: ";
    getline(cin, text2);

    // Создание множеств уникальных слов
    unordered_set<string> words1 = getWords(text1);
    unordered_set<string> words2 = getWords(text2);

    cout << "\nОбщие слова:\n";

    bool found = false;

    // Поиск пересечения двух множеств
    for (const auto& word : words1) {
        if (words2.count(word)) {
            cout << word << " ";
            found = true;
        }
    }

    if (!found) {
        cout << "Общих слов нет.";
    }

    cout << endl;

    return 0;
}