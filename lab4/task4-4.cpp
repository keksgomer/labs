
#include <iostream>
#include <cmath>
#include <iomanip>

int main() {
    double a, b, c;

    std::cout << "Enter a: ";
    std::cin >> a;

    std::cout << "Enter b: ";
    std::cin >> b;

    std::cout << "Enter c: ";
    std::cin >> c;

    if (a == 0) {
        std::cout << "This is not a quadratic equation\n";
    } else {
        double D = b * b - 4 * a * c;

        std::cout << std::fixed << std::setprecision(2);

        if (D > 0) {
            double x1 = (-b + std::sqrt(D)) / (2 * a);
            double x2 = (-b - std::sqrt(D)) / (2 * a);

            std::cout << "Two roots: x1 = " << x1
                      << ", x2 = " << x2 << "\n";
        } else if (D == 0) {
            double x = -b / (2 * a);

            std::cout << "One root: x = " << x << "\n";
        } else {
            std::cout << "No real roots\n";
        }
    }

    return 0;
}
