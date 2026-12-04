#include <iostream>

using namespace std;

int main() {
    int n;
    cout << "Enter N: ";
    cin >> n;

    if (n <= 1) {
        cout << "Number " << n << " is not perfect\n";
        return 0;
    }

    long long k = 0;

    for (int s = 1; s < n; ++s) {
        if (n % s == 0) {
            k += s;
        }
    }

    if (k == n) {
        cout << "Number " << n << " is perfect\n";
    } else {
        cout << "Number " << n << " is not perfect\n";
    }

    return 0;
}