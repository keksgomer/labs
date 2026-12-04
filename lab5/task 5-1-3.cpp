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
    std::cout << "Enter " << n << " numbers: ";
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
    }

    // Bubble sort
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) {
            break;   // no swaps — the array is already sorted
        }
    }

    std::cout << "Sorted array: ";
    for (int i = 0; i < n; ++i) {
        std::cout << a[i] << " ";
    }
    std::cout << "\n";
    return 0;
}