#include "geometry.h"
#include <cmath>

// Округляем число пи до заданного количества знаков.
double circleArea(double radius, int precision)
{
    double scale = std::pow(10.0, precision);
    double pi = std::round(std::acos(-1.0) * scale) / scale;
    return pi * radius * radius;
}

// Перемножаем стороны прямоугольника.
double rectangleArea(double a, double b)
{
    return a * b;
}

// Берём половину произведения основания на высоту.
double triangleArea(double base, double height)
{
    return base * height / 2;
}
