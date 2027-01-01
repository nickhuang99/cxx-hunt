#include <iostream>
#include <locale>
#include <regex>
#include <string>

int main()
{
    std::regex re("a+b");
    std::cout << std::boolalpha
              << "match before imbue: " << std::regex_match(std::string("aab"), re) << '\n'
              << "locale: " << re.getloc().name() << '\n';

    re.imbue(std::locale::classic());          // set the locale used by the regex
    std::cout << "locale after imbue: " << re.getloc().name() << '\n';

    re.assign("a+b");                          // recompile with the imbued locale
    std::cout << "match after imbue+assign: "
              << std::regex_match(std::string("aab"), re) << '\n';
}
