
#include <iostream>
#include <algorithm>

int main() {
    double a, b, c;

    std::cout << "Enter the first number: ";
    std::cin >> a;

    std::cout << "Enter the second number: ";
    std::cin >> b;

    std::cout << "Enter the third number: ";
    std::cin >> c;

    double maximum = std::max({a, b, c});

    std::cout << "Maximum: " << maximum << "\n";

    return 0;
}
