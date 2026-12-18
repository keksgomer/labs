#include <iostream>
#include <vector>
#include <set>
#include <string>
#include <windows.h>

int main() {
    // Поддержка русского языка
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    std::vector<std::string> ips = {
        "192.168.1.1", "10.0.0.5", "192.168.1.1",
        "172.16.0.1", "10.0.0.5", "8.8.8.8"
    };

    // std::set автоматически удаляет дубликаты и сортирует
    std::set<std::string> uniqueIps(ips.begin(), ips.end());

    std::cout << "Уникальные IP:\n";

    for (const auto& ip : uniqueIps) {
        std::cout << ip << "\n";
    }

    return 0;
}