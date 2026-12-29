#include "fibonacci.h"
#include "geometry.h"
#include "power.h"
#include "sorting.h"
#include <cmath>
#include <iostream>
#include <stdexcept>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
// Запускаем выбранную операцию и обрабатываем ошибки.
int main()
{
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif
    int choice, n;
    double a, b, result;
    while (true)
    {
        cout << "\n1. Площадь круга\n2. Площадь прямоугольника\n3. Площадь треугольника\n"
                "4. Возведение в степень\n5. Сравнение времени работы\n6. Числа Фибоначчи\n"
                "7. Сортировка строк\n0. Выход\nВыбор: ";
        if (!(cin >> choice) || choice == 0)
            return 0;
        try
        {
            switch (choice)
            {
            case 1:
                cout << "Радиус и точность Пи (-1 по умолчанию): ";
                if (!(cin >> a >> n))
                    return 0;
                result = n == -1 ? circleArea(a) : circleArea(a, n);
                cout << "Площадь: " << result << endl;
                break;
            case 2:
            case 3:
                cout << (choice == 2 ? "Две стороны: " : "Основание и высота: ");
                if (!(cin >> a >> b))
                    return 0;
                result = choice == 2 ? rectangleArea(a, b) : triangleArea(a, b);
                cout << "Площадь: " << result << endl;
                break;
            case 4:
                cout << "Основание и показатель: ";
                if (!(cin >> a >> n))
                    return 0;
                if (a == 0 && n < 0)
                    throw invalid_argument("Деление на ноль");
                cout << "Рекурсия: " << power(a, n) << "\nЦикл: " << iterativePower(a, n) << "\nstd::pow: " << pow(a, n)
                     << endl;
                break;
            case 5:
                comparePower();
                break;
            case 6: {
                cout << "Номер числа (0–92): ";
                if (!(cin >> n))
                    return 0;
                auto f = fibonacci(n);
                cout << "Число Фибоначчи: " << f << endl;
                break;
            }
            case 7:
                sortWords();
                break;
            default:
                cout << "Нет такого пункта\n";
            }
        }
        catch (const exception &e)
        {
            cout << "Ошибка: " << e.what() << endl;
        }
    }
}
