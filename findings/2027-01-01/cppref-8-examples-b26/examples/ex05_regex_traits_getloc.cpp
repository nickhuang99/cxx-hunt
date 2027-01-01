#include <iostream>
#include <regex>

int main()
{
    std::regex_traits<char> traits;
    std::locale loc = traits.getloc();     // the locale used by the traits object
    std::cout << "locale: " << loc.name() << '\n';

    traits.imbue(std::locale::classic());
    std::cout << "after imbue: " << traits.getloc().name() << '\n';
}
