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
#include <map>
#include <regex>
int main(int, char **argv)
{
    auto dir = programDir(argv[0]);
    ifstream input(dir / "app.log");
    if (!input.is_open())
    {
        input.open(dir / "example.log");
        if (!input.is_open())
        {
            cerr << "Не удалось открыть журнал.\n";
            return 1;
        }
        cout << "Используется пример example.log\n";
    }
    map<string, int> counts = {{"ERROR", 0}, {"WARNING", 0}, {"INFO", 0}};
    regex level(R"(\b(ERROR|WARNING|INFO)\b)");
    string line, errors;
    smatch match;
    // Первое обозначение уровня в строке определяет тип записи.
    while (getline(input, line))
    {
        if (regex_search(line, match, level))
        {
            string type = match.str();
            ++counts[type];
            if (type == "ERROR")
                errors += line + "\n";
        }
    }
    if (input.bad())
        return 1;
    input.close();
    ofstream filtered(dir / "errors_5.log"), report(dir / "report.txt");
    if (!filtered.is_open() || !report.is_open())
    {
        cerr << "Не удалось создать файлы отчёта.\n";
        return 1;
    }
    filtered << errors;
    for (auto &entry : counts)
    {
        string row = entry.first + ": " + to_string(entry.second) + "\n";
        cout << row;
        report << row;
    }
    filtered.close();
    report.close();
    if (!filtered || !report)
    {
        cerr << "Ошибка записи.\n";
        return 1;
    }
}
