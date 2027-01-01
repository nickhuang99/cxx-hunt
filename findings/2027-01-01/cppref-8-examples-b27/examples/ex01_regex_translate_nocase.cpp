#include <iostream>
#include <regex>

int main()
{
    std::regex_traits<char> traits;
    std::cout << std::boolalpha
              << "translate_nocase('A') == translate_nocase('a'): "
              << (traits.translate_nocase('A') == traits.translate_nocase('a')) << '\n'
              << "translate_nocase('a') == translate_nocase('a'): "
              << (traits.translate_nocase('a') == traits.translate_nocase('a')) << '\n';
}
