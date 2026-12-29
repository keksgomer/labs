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

void filterErrors(const filesystem::path& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cerr << "Файл app.log не найден!" << endl;
        return;
    }

    string line;
    int lineNum = 0;

    while (getline(file, line)) {
        lineNum++;

        if (line.find("ERROR") != string::npos) {
            cout << "Строка " << lineNum << ": "
                 << line << endl;
        }
    }

    file.close();
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    filterErrors(getFilePath("app.log"));

    return 0;
}