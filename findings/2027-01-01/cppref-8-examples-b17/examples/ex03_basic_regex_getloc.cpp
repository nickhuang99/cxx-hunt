#include <iostream>
#include <locale>
#include <regex>

int main()
{
    std::regex r("x");

    // getloc() returns the locale associated with the regex
    std::locale loc = r.getloc();
    std::cout << std::boolalpha
              << "getloc() == std::locale(): " << (loc == std::locale()) << '\n'
              << "getloc().name() = \"" << loc.name() << "\"\n";
}
