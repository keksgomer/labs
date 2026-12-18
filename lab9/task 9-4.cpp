#include <iostream>
#include <ranges>
#include <windows.h>
#include <string>
#include <sstream>

using namespace std;

// Функция безопасного ввода целого числа
int input_number(string message) {
    string input;
    int number;
    char extra;

    while (true) {
        cout << message;
        getline(cin, input);

        stringstream ss(input);

        // Проверка, что введено только целое число
        if (ss >> number && !(ss >> extra)) {
            return number;
        }

        cout << "Ошибка! Введите целое число." << endl;
    }
}

// Генератор четных чисел
auto even_generator(int a, int b) {
    return views::iota((long long)a, (long long)b + 1)
        | views::filter([](long long x) {
            return x % 2 == 0;
        });
}

int main() {
    // Поддержка русского языка
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    int a, b;

    a = input_number("Введите начало диапазона: ");
    b = input_number("Введите конец диапазона: ");

    // Проверка корректности диапазона
    if (a > b) {
        cout << "Ошибка: неверный диапазон!" << endl;
        return 1;
    }

    cout << "Четные числа: ";

    // Получение чисел из генератора
    for (auto x : even_generator(a, b)) {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}