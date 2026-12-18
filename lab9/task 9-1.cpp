#include <iostream>
#include <string>
#include <map>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <windows.h>

int main() {
    // Поддержка русского языка
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    std::string text = "Python это круто. Python прост. Python мощен!";

    // Убираем пунктуацию и приводим к нижнему регистру
    text.erase(std::remove_if(text.begin(), text.end(),
        [](unsigned char c) { return std::ispunct(c); }),
        text.end());

    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) { return std::tolower(c); });

    // Подсчет
    std::map<std::string, int> wordFreq;
    std::istringstream iss(text);
    std::string word;

    while (iss >> word) {
        wordFreq[word]++;
    }

    // Поиск максимума
    std::string mostCommon;
    int maxCount = 0;

    for (const auto& [w, count] : wordFreq) {
        if (count > maxCount) {
            maxCount = count;
            mostCommon = w;
        }
    }

    std::cout << "Самое частое: " << mostCommon
              << " (" << maxCount << ")\n";

    return 0;
}