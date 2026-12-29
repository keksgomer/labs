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
#include <stdexcept>
#include <vector>
vector<string> safeRead(const fs::path &name)
{
    try
    {
        ifstream input(name);
        if (!input.is_open())
            throw runtime_error("open");
        // Конец файла штатный, исключение нужно только при ошибке чтения.
        input.exceptions(ios::badbit);
        vector<string> lines;
        string line;
        while (getline(input, line))
            lines.push_back(line);
        input.close();
        return lines;
    }
    catch (const exception &)
    {
        cout << "Не удалось прочитать файл. Пожалуйста, проверьте имя и права доступа.\n";
        return {};
    }
}
int main(int, char **argv)
{
    auto dir = programDir(argv[0]);
    cout << "Имя файла: ";
    string name;
    getline(cin, name);
    auto lines = safeRead(dir / fs::u8path(name));
    cout << "Прочитано строк: " << lines.size() << '\n';
    for (const auto &line : lines)
        cout << line << '\n';
}
