#include <iostream>
#include <string>
#include <regex>

int main() {
    std::string html_text = "<h1>Header</h1> <p>Hello, <b>world</b>!</p>";

    if (html_text.empty()) {
        std::cout << "String is empty\n";
        return 0;
    }

    std::regex tag_pattern("<[^>]+>");
    std::string clean_text = std::regex_replace(html_text, tag_pattern, "");

    std::cout << "Result: " << clean_text << "\n";
    return 0;
}
