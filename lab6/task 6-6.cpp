#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> numbers = {1, 3, 2, 3, 4, 3, 2, 1};

    if (numbers.empty()) {
        std::cout << "List is empty\n";
        return 0;
    }

    int most_common = numbers[0];
    int max_count = 0;

    for (int x : numbers) {
        int current_count = std::count(numbers.begin(), numbers.end(), x);
        if (current_count > max_count) {
            max_count = current_count;
            most_common = x;
        }
    }

    std::cout << "Most common element: " << most_common
              << " (Found " << max_count << ")\n";

    return 0;
}