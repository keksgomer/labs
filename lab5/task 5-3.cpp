#include <iostream>

int main() {
    int n;
    std::cout << "Enter N: ";
    std::cin >> n;

    long long a = 0, b = 1;

    std::cout << "First " << n << " Fibonacci numbers:\n";
    for (int i = 0; i < n; ++i) {
        std::cout << a << " ";
        long long temp = a + b;
        a = b;
        b = temp;
    }
    std::cout << "\n";

    return 0;
}