#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    ifstream file("logs.txt");
    if (!file)
    {
        cerr << "Не удалось открыть logs.txt\n";
        return 1;
    }
    set<string> addresses;
    map<string, int> count200;
    string line;
    while (getline(file, line))
    {
        string ip, status;
        // Убираем скобки в строках вида [IP] [STATUS].
        for (char &c : line)
            if (c == '[' || c == ']')
                c = ' ';
        istringstream row(line);
        if (!(row >> ip >> status))
            continue;
        // Учитываем адрес даже при отсутствии успешных запросов.
        addresses.insert(ip);
        if (status == "200")
            ++count200[ip];
    }
    cout << "Уникальных IP-адресов: " << addresses.size() << "\nЗапросы со статусом 200:\n";
    for (const auto &ip : addresses)
        cout << ip << " — " << count200[ip] << '\n';
}
