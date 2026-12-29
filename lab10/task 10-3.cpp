#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <filesystem>
#include <windows.h>

using namespace std;

struct Product {
    string name;
    double price;
};

filesystem::path getFilePath(const string& filename) {
    wchar_t path[32768];
    DWORD length = GetModuleFileNameW(NULL, path, 32768);

    if (length == 0 || length >= 32768) {
        return {};
    }

    return filesystem::path(path).parent_path() / filename;
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    ifstream file(getFilePath("purchases.txt"));

    if (!file.is_open()) {
        cerr << "Файл purchases.txt не найден!" << endl;
        return 1;
    }

    vector<Product> expensiveProducts;
    string line;
    double totalSum = 0;

    while (getline(file, line)) {
        if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) {
            line.erase(0, 3);
        }

        stringstream ss(line);
        Product product;

        if (getline(ss, product.name, ';') && ss >> product.price) {
            totalSum += product.price;

            if (product.price > 1000) {
                expensiveProducts.push_back(product);
            }
        }
        else {
            cout << "Некорректная строка: " << line << endl;
        }
    }

    file.close();

    cout << fixed << setprecision(2);

    cout << "Общая стоимость покупок: "
         << totalSum << " руб." << endl;

    cout << "\nПокупки дороже 1000 рублей:" << endl;

    if (expensiveProducts.empty()) {
        cout << "Таких покупок нет." << endl;
    }
    else {
        for (const Product& product : expensiveProducts) {
            cout << product.name << " - "
                 << product.price << " руб." << endl;
        }
    }

    return 0;
}