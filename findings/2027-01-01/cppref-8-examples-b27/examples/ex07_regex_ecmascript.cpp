#include <iostream>
#include <regex>
#include <string>

int main()
{
    // ECMAScript is the default grammar used by std::basic_regex
    std::regex re(R"(\b(\w+)\s(\w+)\b)");          // ECMAScript syntax by default
    std::string s = "hello world";
    std::smatch m;
    std::cout << std::boolalpha << std::regex_search(s, m, re) << '\n'
              << "whole: " << m[0] << '\n'
              << "group 1: " << m[1] << '\n'
              << "group 2: " << m[2] << '\n';
}
