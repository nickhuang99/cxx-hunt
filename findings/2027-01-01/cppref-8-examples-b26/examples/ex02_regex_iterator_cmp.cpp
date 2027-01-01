#include <iostream>
#include <regex>
#include <string>

int main()
{
    const std::string s = "a1 b22 c333";
    const std::regex re(R"([a-z](\d+))");

    std::sregex_iterator it(s.begin(), s.end(), re);
    std::sregex_iterator end;

    std::cout << std::boolalpha << (it == end) << '\n';     // false: there are matches
    int n = 0;
    for (; it != end; ++it)
        ++n;
    std::cout << "matches: " << n << '\n'
              << "after loop it == end: " << (it == end) << '\n';
}
