#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <windows.h>

using namespace std;

filesystem::path getFilePath(const string& filename) {
    wchar_t path[32768];
    DWORD length = GetModuleFileNameW(NULL, path, 32768);

    if (length == 0 || length >= 32768) {
        return {};
    }

    return filesystem::path(path).parent_path() / filename;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    ifstream input(getFilePath("numbers.txt"));

    if (!input.is_open()) {
        cerr << "Файл numbers.txt не найден!" << endl;
        return 1;
    }

    double number;
    double sum = 0;
    int count = 0;

    while (input >> number) {
        sum += number;
        count++;
    }

    input.close();

    if (count == 0) {
        cout << "В файле нет чисел!" << endl;
        return 1;
    }

    double average = sum / count;

    ofstream output(getFilePath("result.txt"));

    if (!output.is_open()) {
        cerr << "Ошибка создания файла result.txt!" << endl;
        return 1;
    }

    output << "Сумма: " << sum << endl;
    output << "Среднее арифметическое: " << average << endl;

    output.close();

    cout << "Сумма: " << sum << endl;
    cout << "Среднее арифметическое: " << average << endl;
    cout << "Результат сохранен в result.txt" << endl;

    return 0;
}