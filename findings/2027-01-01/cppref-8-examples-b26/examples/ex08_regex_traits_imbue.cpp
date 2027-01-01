#include <iostream>
#include <regex>
#include <string>

int main()
{
    std::regex_traits<char> traits;
    std::cout << "initial locale: " << traits.getloc().name() << '\n';
    traits.imbue(std::locale::classic());
    std::cout << "after imbue:    " << traits.getloc().name() << '\n';

    const std::string name = "alnum";
    auto cls = traits.lookup_classname(name.begin(), name.end());
    std::cout << std::boolalpha << "isctype('a', alnum): " << traits.isctype('a', cls) << '\n'
              << "isctype('1', alnum): " << traits.isctype('1', cls) << '\n';
}
