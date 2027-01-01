#include <iostream>
#include <regex>
#include <string>

int main()
{
    std::regex r1("a+");
    std::regex r2;

    // (5) assign from a string with explicit syntax flags
    r2.assign("b+", std::regex_constants::ECMAScript);

    std::cout << std::boolalpha
              << "r2 matches 'bbb': " << std::regex_match(std::string("bbb"), r2) << '\n'
              << "r1 matches 'bbb': " << std::regex_match(std::string("bbb"), r1) << '\n';

    r1 = r2;                              // (1) copy assign
    std::cout << "after copy assign, r1 matches 'bbb': "
              << std::regex_match(std::string("bbb"), r1) << '\n';
}
