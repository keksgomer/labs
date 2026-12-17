#include "recursive_algorithms.h"

#include <cstddef>
#include <set>
#include <stdexcept>
#include <utility>
#include <locale>

namespace rec {
namespace {
// Внутренняя рекурсивная функция без повторных проверок.
std::vector<std::vector<int>> subsetsRec(const std::vector<int>& elements,
                                         std::size_t index) {
    if (index == elements.size()) {
        return {{}};  // базовый случай: одно пустое подмножество
    }
    std::vector<std::vector<int>> rest = subsetsRec(elements, index + 1);
    std::vector<std::vector<int>> result = rest;  // блок "без элемента"
    for (const auto& s : rest) {                  // блок "с элементом"
        std::vector<int> with = s;
        with.insert(with.begin(), elements[index]);
        result.push_back(std::move(with));
    }
    return result;
}

}  // namespace

std::vector<Move> hanoi(int n, char source, char target, char auxiliary) {
    if (n < 0) {
        throw std::invalid_argument(
            "Количество дисков не может быть отрицательным");
    }
    if (n == 0) {
        return {};  // базовый случай: перекладывать нечего
    }
    // Шаг 1: переносим n-1 дисков на вспомогательный стержень.
    std::vector<Move> moves = hanoi(n - 1, source, auxiliary, target);
    // Шаг 2: перекладываем самый большой диск на целевой стержень.
    moves.push_back({n, source, target});
    // Шаг 3: переносим n-1 дисков поверх большого диска.
    std::vector<Move> rest = hanoi(n - 1, auxiliary, target, source);
    moves.insert(moves.end(), rest.begin(), rest.end());
    return moves;
}

long long hanoiCount(int n) {
    if (n < 0) {
        throw std::invalid_argument(
            "Количество дисков не может быть отрицательным");
    }
    if (n == 0) {
        return 0;
    }
    return 2 * hanoiCount(n - 1) + 1;
}

std::vector<std::vector<int>> subsets(const std::vector<int>& elements) {
    const std::set<int> unique(elements.begin(), elements.end());
    if (unique.size() != elements.size()) {
        throw std::invalid_argument("Элементы множества должны быть различны");
    }
    return subsetsRec(elements, 0);
}

long long subsetsCount(int n) {
    if (n < 0) {
        throw std::invalid_argument(
            "Размер множества не может быть отрицательным");
    }
    if (n == 0) {
        return 1;
    }
    return 2 * subsetsCount(n - 1);
}

}  // namespace rec