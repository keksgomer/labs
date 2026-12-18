#include "geometry.h"
#include "power.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <windows.h>
using namespace std;

// Показываем меню до выбора выхода или завершения ввода.
int main()
{   
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    cout << setprecision(12);
    while (true)
    {
        cout << "\n1. Площадь круга\n2. Площадь прямоугольника\n"
                "3. Площадь треугольника\n4. Возведение в степень\n"
                "5. Сравнение времени работы\n0. Выход\nВыбор: ";
        int choice;
        if (!(cin >> choice) || choice == 0)
            break;
        double a, b;
        int precision, exp;        
        switch (choice)
        {
        case 1:
            cout << "Радиус и точность пи (0–15, -1 по умолчанию): ";
            if (!(cin >> a >> precision))
                return 1;
            if (a < 0 || precision < -1 || precision > 15)
            {
                cout << "Проверьте радиус и точность.\n";
                break;
            }
            cout << "Площадь = " << (precision == -1 ? circleArea(a) : circleArea(a, precision)) << '\n';
            break;
        case 2:
        case 3:
            cout << (choice == 2 ? "Две стороны: " : "Основание и высота: ");
            if (!(cin >> a >> b))
                return 1;
            if (a < 0 || b < 0)
            {
                cout << "Длины не могут быть отрицательными.\n";
                break;
            }
            cout << "Площадь = " << (choice == 2 ? rectangleArea(a, b) : triangleArea(a, b)) << '\n';
            break;
        case 4:
            cout << "Основание и целый показатель: ";
            if (!(cin >> a >> exp))
                return 1;
            if (a == 0 && exp < 0)
            {
                cout << "Ноль нельзя возвести в отрицательную степень.\n";
                break;
            }
            cout << "Рекурсия = " << power(a, exp) << "\nЦикл = " << iterativePower(a, exp)
                 << "\nstd::pow = " << std::pow(a, exp) << '\n';
            break;
        case 5:
            comparePower();
            break;
        default:
            cout << "Выберите пункт от 0 до 5.\n";
        }
    }
    return 0;
}
