#include <iostream>
#include <vector>
#include <tuple>
#include <iomanip>
#include <string>
#include <numeric>

int main() {
    std::vector<std::tuple<std::string, int, double>> students = {
        {"Ivan", 25, 4.5},
        {"Maria", 22, 4.85},
        {"Peter", 30, 4.2},
        {"Anna", 20, 4.95}
    };

    // Header
    std::cout << std::left << std::setw(12) << "Name"
              << std::right << std::setw(8) << "Age"
              << std::setw(8) << "GPA" << "\n";
    std::cout << std::string(28, '-') << "\n";

    // Data
    std::cout << std::fixed << std::setprecision(2);
    double totalGpa = 0;

    for (const auto& [name, age, gpa] : students) {
        std::cout << std::left << std::setw(12) << name
                  << std::right << std::setw(8) << age
                  << std::setw(8) << gpa << "\n";
        totalGpa += gpa;
    }

    // Total
    std::cout << std::string(28, '-') << "\n";
    double avgGpa = totalGpa / students.size();
    std::cout << std::left << std::setw(12) << "Average GPA"
              << std::right << std::setw(8) << ""
              << std::setw(8) << avgGpa << "\n";

    return 0;
}
