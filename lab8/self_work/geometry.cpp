#include "geometry.h"
#include <cmath>
#include <stdexcept>

// Проверяет размер фигуры.
static void check(double x)
{
    if (!std::isfinite(x) || x <= 0)
        throw std::invalid_argument("Размер должен быть положительным.");
}
// Проверяет, помещается ли результат в double.
static double checkedArea(double area)
{
    if (!std::isfinite(area) || area == 0)
        throw std::range_error("Площадь вне диапазона double.");
    return area;
}
// Округляет пи и вычисляет площадь круга.
double circleArea(double radius, int precision)
{
    check(radius);
    if (precision < 0 || precision > 15)
        throw std::invalid_argument("Точность должна быть от 0 до 15.");
    double scale = std::pow(10.0, precision);
    double pi = std::round(std::acos(-1.0) * scale) / scale;
    return checkedArea(pi * radius * radius);
}
// Проверяет обе стороны прямоугольника.
double rectangleArea(double a, double b)
{
    check(a);
    check(b);
    return checkedArea(a * b);
}
// Делит больший множитель пополам до умножения.
double triangleArea(double base, double height)
{
    check(base);
    check(height);
    return checkedArea(base > height ? (base / 2) * height : base * (height / 2));
}
