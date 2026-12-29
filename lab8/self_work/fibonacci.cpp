#include "fibonacci.h"
#include <map>
#include <stdexcept>
using namespace std;
// Сохраняем вычисленные значения между вызовами.
long long fibonacci(int n)
{
    if (n < 0 || n > 92)
        throw invalid_argument("0–92");
    static map<int, long long> cache = {{0, 0}, {1, 1}};
    if (!cache.count(n))
        cache[n] = fibonacci(n - 1) + fibonacci(n - 2);
    return cache.at(n);
}
