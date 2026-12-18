#include <iostream>
#include <map>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Добавление товара
void addProduct(map<string, int>& inventory, string name, int count) {
    inventory[name] += count;
    cout << "Товар добавлен!\n";
}

// Удаление товара
void removeProduct(map<string, int>& inventory, string name) {
    if (inventory.count(name)) {
        inventory.erase(name);
        cout << "Товар удалён!\n";
    } else {
        cout << "Товар не найден!\n";
    }
}

// Обновление количества товара
void updateProduct(map<string, int>& inventory, string name, int count) {
    if (inventory.count(name)) {
        inventory[name] = count;
        cout << "Количество обновлено!\n";
    } else {
        cout << "Товар не найден!\n";
    }
}

// Вывод инвентаря
void showInventory(const map<string, int>& inventory) {
    if (inventory.empty()) {
        cout << "Инвентарь пуст!\n";
        return;
    }

    cout << "\nСписок товаров:\n";

    for (const auto& item : inventory) {
        cout << item.first << " - " << item.second << " шт.\n";
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    map<string, int> inventory;
    string name;
    int count, choice;

    while (true) {
        cout << "\nМеню:\n";
        cout << "1. Добавить товар\n";
        cout << "2. Удалить товар\n";
        cout << "3. Изменить количество\n";
        cout << "4. Показать инвентарь\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";

        if (!(cin >> choice)) {
            break;
        }

        switch (choice) {
        case 1:
            cout << "Введите название товара: ";
            getline(cin >> ws, name);

            cout << "Введите количество: ";
            if (!(cin >> count) || count < 0) {
                cout << "Ошибка ввода количества!\n";
                break;
            }

            addProduct(inventory, name, count);
            break;

        case 2:
            cout << "Введите название товара: ";
            getline(cin >> ws, name);

            removeProduct(inventory, name);
            break;

        case 3:
            cout << "Введите название товара: ";
            getline(cin >> ws, name);

            cout << "Введите новое количество: ";
            if (!(cin >> count) || count < 0) {
                cout << "Ошибка ввода количества!\n";
                break;
            }

            updateProduct(inventory, name, count);
            break;

        case 4:
            showInventory(inventory);
            break;

        case 0:
            cout << "Выход из программы.\n";
            return 0;

        default:
            cout << "Неверный выбор!\n";
        }
    }

    return 0;
}