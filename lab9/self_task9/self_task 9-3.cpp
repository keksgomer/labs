#include <iostream>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Функция разбиения списка на подсписки
vector<vector<int>> batchGenerator(const vector<int>& numbers, int size) {
    vector<vector<int>> result;
    vector<int> batch;

    if (size <= 0) {
        return result;
    }

    for (int number : numbers) {
        batch.push_back(number);

        // Если подсписок заполнен, добавляем его в результат
        if (batch.size() == static_cast<size_t>(size)) {
            result.push_back(batch);
            batch.clear();
        }
    }

    // Добавляем оставшиеся элементы
    if (!batch.empty()) {
        result.push_back(batch);
    }

    return result;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    int n, size;

    cout << "Введите количество элементов: ";

    if (!(cin >> n) || n <= 0) {
        cout << "Ошибка: неверное количество элементов!\n";
        return 1;
    }

    vector<int> numbers(n);

    cout << "Введите элементы списка: ";

    for (int i = 0; i < n; i++) {
        if (!(cin >> numbers[i])) {
            cout << "Ошибка ввода!\n";
            return 1;
        }
    }

    cout << "Введите размер подсписка: ";

    if (!(cin >> size) || size <= 0) {
        cout << "Ошибка: размер должен быть больше нуля!\n";
        return 1;
    }

    // Вызов функции разбиения
    vector<vector<int>> result = batchGenerator(numbers, size);

    cout << "\nПолученные подсписки:\n";

    // Вывод подсписков
    for (const auto& batch : result) {
        cout << "[ ";

        for (int number : batch) {
            cout << number << " ";
        }

        cout << "]\n";
    }

    return 0;
}