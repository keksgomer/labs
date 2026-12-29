#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <map>
#include <iomanip>
#include <filesystem>
#include <windows.h>

using namespace std;

struct Student {
    int sum = 0;
    int count = 0;
};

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

    ifstream file(getFilePath("grades.csv"));

    if (!file.is_open()) {
        cerr << "Файл grades.csv не найден!" << endl;
        return 1;
    }

    map<string, Student> students;

    string line;
    string name;
    string subject;
    int grade;

    // Пропускаем заголовок таблицы
    getline(file, line);

    while (getline(file, line)) {
        stringstream ss(line);

        if (getline(ss, name, ',') &&
            getline(ss, subject, ',') &&
            ss >> grade && grade >= 1 && grade <= 5) {

            students[name].sum += grade;
            students[name].count++;
        }
    }

    file.close();

    cout << "Средний балл студентов:" << endl;
    cout << fixed << setprecision(2);

    for (const auto& student : students) {
        double average = static_cast<double>(student.second.sum)
                         / student.second.count;

        cout << student.first << ": "
             << average << endl;
    }

    return 0;
}