#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <numeric>
#include <algorithm>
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

    ifstream file(getFilePath("numbers.txt"));

    if (!file.is_open()) {
        cerr << "Файл numbers.txt не найден!" << endl;
        return 1;
    }

    vector<double> numbers;
    double num;

    while (file >> num) {
        numbers.push_back(num);
    }

    file.close();

    if (numbers.empty()) {
        cout << "В файле нет чисел!" << endl;
        return 1;
    }

    double sum = accumulate(numbers.begin(), numbers.end(), 0.0);
    double avg = sum / numbers.size();
    double maxVal = *max_element(numbers.begin(), numbers.end());

    cout << "Сумма: " << sum << endl;
    cout << "Среднее: " << avg << endl;
    cout << "Максимум: " << maxVal << endl;

    return 0;
}