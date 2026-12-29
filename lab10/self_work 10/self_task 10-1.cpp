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

void showNotes() {
    ifstream file(getFilePath("notes.txt"));

    if (!file.is_open()) {
        cerr << "Ошибка открытия файла!" << endl;
        return;
    }

    string line;

    cout << "\nВсе записи:" << endl;

    while (getline(file, line)) {
        cout << line << endl;
    }

    file.close();
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    ofstream file(getFilePath("notes.txt"), ios::app);

    if (!file.is_open()) {
        cerr << "Ошибка открытия файла!" << endl;
        return 1;
    }

    string text;

    cout << "Введите строки текста." << endl;
    cout << "Для завершения нажмите Enter на пустой строке."
         << endl;

    while (getline(cin, text) && !text.empty()) {
        file << text << endl;
    }

    file.close();

    cout << "Записи сохранены!" << endl;

    showNotes();

    return 0;
}