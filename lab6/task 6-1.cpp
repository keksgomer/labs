#include <algorithm>
#include <numeric>
#include <random>
#include <iomanip>
#include <iostream>
#include <vector>

int main() {
    int n;
    std::cout << "Enter N: ";
    std::cin >> n;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(1, 100);

    std::vector<int> numbers(n);
    for (int& x : numbers) x = dist(gen);

    std::cout << "Original list: ";
    for (int x : numbers) std::cout << x << " ";
    std::cout << "\n";

    int sum = std::accumulate(numbers.begin(), numbers.end(), 0);
    std::cout << "Sum: " << sum << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Average: " << static_cast<double>(sum) / n << "\n";
    std::cout << "Minimum: " << *std::min_element(numbers.begin(), numbers.end()) << "\n";
    std::cout << "Maximum: " << *std::max_element(numbers.begin(), numbers.end()) << "\n";

    std::sort(numbers.begin(), numbers.end());
    std::cout << "Sorted: ";
    for (int x : numbers) std::cout << x << " ";
    std::cout << "\n";

    // Removing duplicates
    numbers.erase(std::unique(numbers.begin(), numbers.end()), numbers.end());
    std::cout << "Without duplicates: ";
    for (int x : numbers) std::cout << x << " ";
    std::cout << "\n";

    return 0;
}