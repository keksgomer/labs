
#include <iostream>

int main() {
    double a, b, c;

    std::cout << "Enter side a: ";
    std::cin >> a;

    std::cout << "Enter side b: ";
    std::cin >> b;

    std::cout << "Enter side c: ";
    std::cin >> c;

    if (a + b > c && a + c > b && b + c > a) {
        if (a == b && b == c) {
            std::cout << "Equilateral triangle\n";
        } else if (a == b || a == c || b == c) {
            std::cout << "Isosceles triangle\n";
        } else {
            std::cout << "Scalene triangle\n";
        }
    } else {
        std::cout << "The triangle does not exist\n";
    }

    return 0;
}
