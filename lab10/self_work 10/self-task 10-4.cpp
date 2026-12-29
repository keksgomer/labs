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

    ifstream input(getFilePath("app.log"));

    if (!input.is_open()) {
        cerr << "Файл app.log не найден!" << endl;
        return 1;
    }

    ofstream output(getFilePath("errors.log"));

    if (!output.is_open()) {
        cerr << "Ошибка создания файла errors.log!" << endl;
        return 1;
    }

    string line;
    int count = 0;

    while (getline(input, line)) {
        if (line.find("ERROR") != string::npos) {
            output << line << endl;
            count++;
        }
    }

    input.close();
    output.close();

    cout << "Фильтрация завершена!" << endl;
    cout << "Количество найденных ошибок: " << count << endl;
    cout << "Результат сохранен в errors.log" << endl;

    return 0;
}