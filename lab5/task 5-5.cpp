#include <iostream>

int main() {
    int n;
    std::cout << "Enter a number: ";
    std::cin >> n;

    int original = n;
    int count = 0;
    int total = 0;
    int product = 1;
    int reversedNum = 0;

    while (n > 0) {
        int digit = n % 10;
        ++count;
        total += digit;
        product *= digit;
        reversedNum = reversedNum * 10 + digit;
        n /= 10;
    }

    std::cout << "Number of digits: " << count << "\n";
    std::cout << "Sum of digits: " << total << "\n";
    std::cout << "Product of digits: " << product << "\n";
    std::cout << "Reversed number: " << reversedNum << "\n";

    return 0;
}