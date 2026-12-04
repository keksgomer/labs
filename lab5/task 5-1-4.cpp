#include <iostream>
#include <vector>

int main() {
    int n;
    std::cout << "Enter N: ";
    std::cin >> n;
    if (n <= 0) {
        std::cout << "N must be positive\n";
        return 0;
    }

    std::vector<int> a(n);
    std::cout << "Enter " << n << " numbers in ascending order: ";
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    int target;
    std::cout << "Enter the number to search: ";
    std::cin >> target;

    int left = 0, right = n - 1;
    int index = -1;
    int steps = 0;
    while (left <= right) {
        ++steps;
        int mid = left + (right - left) / 2;
        if (a[mid] == target) {
            index = mid;
            break;
        }
        if (a[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    if (index >= 0) {
        std::cout << "Found at index " << index
                  << " (position " << index + 1 << ")\n";
    } else {
        std::cout << "Not found\n";
    }
    std::cout << "Comparisons: " << steps << "\n";
    return 0;
}