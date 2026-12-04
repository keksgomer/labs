#include <iostream>

int main() {
    int n = 5;

    // Rectangle
    std::cout << "Rectangle:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) std::cout << "*";
        std::cout << "\n";
    }

    // Triangle
    std::cout << "\nTriangle:\n";
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < i; ++j) std::cout << "*";
        std::cout << "\n";
    }

    // Christmas tree
    std::cout << "\nChristmas tree:\n";
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < n - i; ++j) std::cout << " ";
        for (int j = 0; j < 2 * i - 1; ++j) std::cout << "*";
        std::cout << "\n";
    }

    // Rhombus
    std::cout << "\nRhombus:\n";
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < n - i; ++j) std::cout << " ";
        for (int j = 0; j < 2 * i - 1; ++j) std::cout << "*";
        std::cout << "\n";
    }
    for (int i = n - 1; i >= 1; --i) {
        for (int j = 0; j < n - i; ++j) std::cout << " ";
        for (int j = 0; j < 2 * i - 1; ++j) std::cout << "*";
        std::cout << "\n";
    }

    return 0;
}