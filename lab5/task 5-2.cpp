#include <iostream>

int main() {
    int n;
    std::cout << "Enter N: ";
    std::cin >> n;

    long long sum = 0;
    long long product = 1;
    long long sum_squares = 0;

    for (int i = 1; i <= n; ++i) {
        sum += i;
        product *= i;
        sum_squares += i * i;
    }

    std::cout << "Sum: " << sum << "\n";
    std::cout << "Factorial: " << product << "\n";
    std::cout << "Sum of squares: " << sum_squares << "\n";

    return 0;
}