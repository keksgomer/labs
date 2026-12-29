#include "sorting.h"
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
// Все слова состоят из строчных русских букв без ё.
void sortWords()
{
    vector<string> words = {"груша", "дом", "арбуз", "кот", "я", "ананас", "лес"};
    cout << "До сортировки: ";
    for (auto &w : words)
        cout << w << " ";
    sort(words.begin(), words.end(),
         [](const string &a, const string &b) { return a.size() == b.size() ? a < b : a.size() < b.size(); });
    cout << "\nПосле сортировки: ";
    for (auto &w : words)
        cout << w << " ";
    cout << endl;
}
