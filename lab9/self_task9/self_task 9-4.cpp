#include <iostream>
#include <map>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

// Одному значению могут соответствовать несколько исходных ключей.
map<int, vector<string>> invert(const map<string, int> &grades)
{
    map<int, vector<string>> result;
    for (const auto &[name, grade] : grades)
        result[grade].push_back(name);
    return result;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    map<string, int> grades = {{"Анна", 5}, {"Иван", 4}, {"Олег", 3}, {"Мария", 5}, {"Павел", 4}};
    cout << "Исходный словарь:\n";
    for (const auto &[name, grade] : grades)
        cout << name << " — " << grade << '\n';
    cout << "После инверсии:\n";
    for (const auto &[grade, names] : invert(grades))
    {
        cout << grade << ":";
        for (const auto &name : names)
            cout << " " << name;
        cout << '\n';
    }
}
