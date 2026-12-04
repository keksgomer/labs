
#include <iostream>
#include <iomanip>

int main() {
    double a, b;
    char operation;

    std::cout << "Enter the first number: ";
    std::cin >> a;

    std::cout << "Enter the second number: ";
    std::cin >> b;

    std::cout << "Enter an operation (+, -, *, /): ";
    std::cin >> operation;

    std::cout << std::fixed << std::setprecision(2);

    switch (operation) {
        case '+':
            std::cout << "Result: " << a + b << "\n";
            break;

        case '-':
            std::cout << "Result: " << a - b << "\n";
            break;

        case '*':
            std::cout << "Result: " << a * b << "\n";
            break;

        case '/':
            if (b == 0) {
                std::cout << "Error: division by zero!\n";
            } else {
                std::cout << "Result: " << a / b << "\n";
            }
            break;

        default:
            std::cout << "Unknown operation\n";
    }

    return 0;
}
