#include <iostream>
#include <iomanip>

int main() {
    double eps;
    std::cout << "Enter the precision (eps): ";
    std::cin >> eps;
    if (eps <= 0) {
        std::cout << "The precision must be positive\n";
        return 0;
    }

    double e = 1.0;     // first term of the series: 1
    double term = 1.0;  // current term 1/n!
    int n = 0;

    while (true) {
        ++n;
        term /= n;      // 1/n! from 1/(n-1)! — no factorial overflow
        if (term < eps) {
            break;      // required precision reached
        }
        e += term;
    }

    std::cout << std::fixed << std::setprecision(10);
    std::cout << "e = " << e << "\n";
    std::cout << "Iterations: " << n << "\n";
    return 0;
}