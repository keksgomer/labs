#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <string>

int main() {
    std::vector<std::tuple<std::string, int, double>> students = {
        {"Ivan", 25, 4.5},
        {"Maria", 22, 4.8},
        {"Peter", 30, 4.2},
        {"Anna", 20, 4.9}
    };

    // Oldest student
    auto oldest = *std::max_element(students.begin(), students.end(),
        [](const auto& a, const auto& b) {
            return std::get<1>(a) < std::get<1>(b);
        });

    std::cout << "Oldest: " << std::get<0>(oldest)
              << ", " << std::get<1>(oldest) << " years old\n";

    // Highest GPA
    auto best = *std::max_element(students.begin(), students.end(),
        [](const auto& a, const auto& b) {
            return std::get<2>(a) < std::get<2>(b);
        });

    std::cout << "Best student: " << std::get<0>(best)
              << ", GPA " << std::get<2>(best) << "\n";

    // Average age
    int totalAge = std::accumulate(students.begin(), students.end(), 0,
        [](int sum, const auto& s) {
            return sum + std::get<1>(s);
        });

    std::cout << std::fixed << std::setprecision(1);
    std::cout << "Average age: "
              << static_cast<double>(totalAge) / students.size() << "\n";

    // Sort by GPA
    std::sort(students.begin(), students.end(),
        [](const auto& a, const auto& b) {
            return std::get<2>(a) > std::get<2>(b);
        });

    std::cout << "\nBy GPA:\n";
    for (const auto& [name, age, gpa] : students) {
        std::cout << name << ": " << gpa << "\n";
    }

    return 0;
}