#ifndef RECURSIVE_ALGORITHMS_H
#define RECURSIVE_ALGORITHMS_H

#include <vector>

namespace rec {

// Одно перемещение диска: номер диска, откуда, куда.
struct Move {
    int disk;
    char from;
    char to;
};

// Возвращает список перемещений для башни из n дисков (рекурсия).
// Базовый случай: n == 0 -> перемещений нет. При n < 0 — исключение.
std::vector<Move> hanoi(int n, char source = 'A', char target = 'C',
                        char auxiliary = 'B');

// Рекурсивный подсчёт числа перемещений: T(n) = 2*T(n-1) + 1, T(0) = 0.
long long hanoiCount(int n);

// Возвращает все подмножества множества (рекурсия).
// Порядок: сначала подмножества без первого элемента, затем с ним.
std::vector<std::vector<int>> subsets(const std::vector<int>& elements);

// Рекурсивный подсчёт числа подмножеств: S(n) = 2*S(n-1), S(0) = 1.
long long subsetsCount(int n);

}  // namespace rec

#endif  // RECURSIVE_ALGORITHMS_H