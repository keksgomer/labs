#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;
namespace fs = std::filesystem;

// Ищем файлы рядом с программой, даже если терминал открыт в другой папке.
fs::path programDir(const char *arg)
{
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    wchar_t path[32768];
    DWORD size = GetModuleFileNameW(nullptr, path, 32768);
    if (size && size < 32768)
        return fs::path(path).parent_path();
#endif
    return fs::absolute(arg).parent_path();
}
#include <vector>
bool saveTasks(const fs::path &path, const vector<string> &tasks)
{
    ofstream output(path);
    if (!output.is_open())
        return false;
    for (const string &task : tasks)
        output << task << '\n';
    output.close();
    return bool(output);
}
int main(int, char **argv)
{
    auto path = programDir(argv[0]) / "tasks.txt";
    vector<string> tasks;
    string line;
    ifstream input(path);
    if (input.is_open())
    {
        while (getline(input, line))
            tasks.push_back(line);
        if (input.bad())
            return 1;
        input.close();
    }
    else if (fs::exists(path))
    {
        cerr << "Не удалось прочитать список.\n";
        return 1;
    }
    while (true)
    {
        cout << "\nСписок задач:\n";
        if (tasks.empty())
            cout << "Пока нет задач.\n";
        for (size_t i = 0; i < tasks.size(); ++i)
            cout << i + 1 << ". " << tasks[i] << '\n';
        cout << "1. Добавить\n2. Отметить выполненной\n0. Выход\nВыбор: ";
        if (!getline(cin, line) || line == "0")
            break;
        if (line == "1")
        {
            cout << "Задача: ";
            if (!getline(cin, line))
                break;
            if (line.empty())
                continue;
            tasks.push_back("[ ] " + line);
        }
        else if (line == "2")
        {
            cout << "Номер задачи: ";
            if (!getline(cin, line))
                break;
            size_t index = 0;
            while (index < tasks.size() && to_string(index + 1) != line)
                ++index;
            if (index == tasks.size())
            {
                cout << "Такой задачи нет.\n";
                continue;
            }
            tasks[index].replace(0, 3, "[X]");
        }
        else
            continue;
        // Сохраняем после каждого изменения.
        if (!saveTasks(path, tasks))
        {
            cerr << "Не удалось сохранить задачи.\n";
            return 1;
        }
    }
}
