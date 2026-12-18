#include "power.h"
#include <chrono>
#include <cmath>
#include <iostream>

// На каждом шаге уменьшаем модуль показателя вдвое.
double power(double base, int exp)
{
    if (exp == 0)
        return 1;
    double half = power(base, exp / 2);
    double result = half * half;
    if (exp % 2 != 0)
        result *= exp > 0 ? base : 1 / base;
    return result;
}

// Применяем тот же алгоритм без рекурсивных вызовов.
double iterativePower(double base, int exp)
{
    double result = 1;
    if (exp < 0)
        base = 1 / base;
    while (exp != 0)
    {
        if (exp % 2 != 0)
            result *= base;
        exp /= 2;
        if (exp != 0)
            base *= base;
    }
    return result;
}

// Приводим std::pow к той же сигнатуре, что и у наших функций.
double standardPower(double base, int exp)
{
    return std::pow(base, exp);
}

// Меняем показатель и сохраняем результат, чтобы компилятор не удалил вычисления.
void measure(const char *name, double (*method)(double, int))
{
    const int count = 1000000;
    volatile double result = 0;
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < count; ++i)
        result = method(1.001, i % 1000 + 1);
    auto finish = std::chrono::steady_clock::now();
    std::chrono::duration<double, std::milli> elapsed = finish - start;
    std::cout << name << " — " << elapsed.count() << " мс\n";
    (void)result;
}

// Используем одинаковые входные данные для всех трёх способов.
void comparePower()
{
    std::cout << "Время за 1 000 000 вызовов (основание 1.001, степени от 1 до 1000)\n";
    measure("Рекурсия", power);
    measure("Цикл", iterativePower);
    measure("std::pow", standardPower);
}
