#include <iostream>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

// Для проверки достаточно уже найденных простых делителей до корня числа.
vector<int> firstPrimes(int n)
{
    vector<int> primes;
    for (int x = 2; static_cast<int>(primes.size()) < n; ++x)
    {
        bool prime = true;
        for (int p : primes)
        {
            if (p > x / p)
                break;
            if (x % p == 0)
            {
                prime = false;
                break;
            }
        }
        if (prime)
            primes.push_back(x);
    }
    return primes;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    const int n = 20;
    cout << "Первые " << n << " простых чисел:\n";
    for (int p : firstPrimes(n))
        cout << p << " ";
    cout << '\n';
}
