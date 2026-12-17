#include <cstddef>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "recursive_algorithms.h"

#ifdef _WIN32
#include <windows.h>  // кириллица в консоли Windows
#endif

namespace {

constexpr int kMaxN = 60;      // 2^n должно помещаться в long long
constexpr int kMaxPrint = 16;  // при большем размере выводим только количество

// Строгий разбор целого числа из строки (отвергает мусор в конце).
int parseInt(const std::string& token, const std::string& error) {
    std::istringstream iss(token);
    int value = 0;
    if (!(iss >> value)) {
        throw std::invalid_argument(error);
    }
    iss >> std::ws;
    if (!iss.eof()) {
        throw std::invalid_argument(error);
    }
    return value;
}

// Форматирование множества в виде {a, b, c}.
std::string fmtSet(const std::vector<int>& items) {
    std::string out = "{";
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (i > 0) {
            out += ", ";
        }
        out += std::to_string(items[i]);
    }
    return out + "}";
}

// 2^n через сдвиг (n <= 60, безопасно для long long).
long long pow2(int n) { return 1LL << n; }

// Ханойские башни: ввод, решение, форматированный вывод.
void runHanoi() {
    std::cout << "Введите количество дисков n: ";
    std::string line;
    std::getline(std::cin, line);
    try {
        const int n = parseInt(line, "Некорректное число дисков");
        if (n < 0) {
            throw std::invalid_argument(
                "Количество дисков не может быть отрицательным");
        }
        if (n > kMaxN) {
            throw std::invalid_argument("Слишком большое n (максимум " +
                                        std::to_string(kMaxN) + ")");
        }
        std::cout << "\n=== Ханойские башни (n = " << n << ") ===\n";
        long long count = 0;
        if (n <= kMaxPrint) {
            const auto moves = rec::hanoi(n);
            for (const auto& m : moves) {
                std::cout << "Переместить диск " << m.disk << " с " << m.from
                          << " на " << m.to << "\n";
            }
            count = static_cast<long long>(moves.size());
        } else {
            count = pow2(n) - 1;
            std::cout << "(n > " << kMaxPrint
                      << ": список перемещений не выводится)\n";
        }
        std::cout << "Всего перемещений: " << count << " (проверка: 2^" << n
                  << " - 1 = " << pow2(n) - 1 << ")\n";
    } catch (const std::exception& error) {
        std::cout << "Ошибка: " << error.what() << "\n";
    }
}

// Перебор подмножеств: ввод, решение, форматированный вывод.
void runSubsets() {
    std::cout << "\nВведите элементы множества через пробел: ";
    std::string line;
    std::getline(std::cin, line);
    try {
        std::istringstream iss(line);
        std::vector<int> elements;
        std::string token;
        while (iss >> token) {
            elements.push_back(parseInt(token, "Некорректный элемент множества"));
        }
        const std::set<int> unique(elements.begin(), elements.end());
        if (unique.size() != elements.size()) {
            throw std::invalid_argument("Элементы множества должны быть различны");
        }
        const int size = static_cast<int>(elements.size());
        if (size > kMaxN) {
            throw std::invalid_argument("Слишком много элементов (максимум " +
                                        std::to_string(kMaxN) + ")");
        }
        std::cout << "\n=== Подмножества множества " << fmtSet(elements)
                  << " ===\n";
        long long count = 0;
        if (size <= kMaxPrint) {
            const auto all = rec::subsets(elements);
            for (const auto& s : all) {
                std::cout << fmtSet(s) << "\n";
            }
            count = static_cast<long long>(all.size());
        } else {
            count = pow2(size);
            std::cout << "(размер > " << kMaxPrint
                      << ": список подмножеств не выводится)\n";
        }
        std::cout << "Всего подмножеств: " << count << " (проверка: 2^" << size
                  << " = " << pow2(size) << ")\n";
    } catch (const std::exception& error) {
        std::cout << "Ошибка: " << error.what() << "\n";
    }
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    runHanoi();
    runSubsets();
    return 0;
}