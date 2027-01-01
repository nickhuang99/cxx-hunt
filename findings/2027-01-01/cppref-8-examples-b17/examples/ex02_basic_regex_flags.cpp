#include <iostream>
#include <regex>

int main()
{
    std::regex a("x");                    // default flags: ECMAScript
    std::regex b("x", std::regex::icase); // case-insensitive

    std::cout << std::boolalpha
              << "a.flags() == ECMAScript: "
              << (a.flags() == std::regex_constants::ECMAScript) << '\n'
              << "b has icase bit: "
              << ((b.flags() & std::regex_constants::icase) != 0) << '\n'
              << "b matches 'X': " << std::regex_match(std::string("X"), b) << '\n';
}
