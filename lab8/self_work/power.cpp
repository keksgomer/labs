#include "power.h"
#include <chrono>
#include <cmath>
#include <iostream>
using namespace std;
// Уменьшаем показатель вдвое.
double power(double b, int n)
{
    if (!n)
        return 1;
    double h = power(b, n / 2);
    return h * h * (n % 2 ? (n > 0 ? b : 1 / b) : 1);
}
// Последовательно возводим основание в квадрат.
double iterativePower(double b, int n)
{
    double result = 1;
    if (n < 0)
        b = 1 / b;
    while (n)
    {
        if (n % 2)
            result *= b;
        b *= b;
        n /= 2;
    }
    return result;
}
// Замеряем миллион вызовов.
static void measure(const char *name, double (*fn)(double, int))
{
    auto start = chrono::steady_clock::now();
    volatile double result = 0;
    for (int i = 0; i < 1000000; i++)
        result = fn(1.001, i % 1000 + 1);
    chrono::duration<double, milli> dt = chrono::steady_clock::now() - start;
    cout << name << " = " << dt.count() << " мс\n";
    (void)result;
}
// Сравниваем методы на одинаковых данных.
void comparePower()
{
    measure("Рекурсия", power);
    measure("Цикл", iterativePower);
    measure("std::pow", [](double b, int n) { return pow(b, n); });
}
