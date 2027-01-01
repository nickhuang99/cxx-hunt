#include <iostream>
#include <regex>
#include <string>

int main()
{
    std::smatch m;
    const std::string s = "abc def";
    std::regex_search(s, m, std::regex("(\\w+) (\\w+)"));

    std::cout << std::boolalpha
              << "m[1] == m[2]: " << (m[1] == m[2]) << '\n'
              << "m[1] != m[2]: " << (m[1] != m[2]) << '\n'
              << "m[1] < m[2]: " << (m[1] < m[2]) << '\n'
              << "m[0] == \"abc def\": " << (m[0] == std::string("abc def")) << '\n';
}
