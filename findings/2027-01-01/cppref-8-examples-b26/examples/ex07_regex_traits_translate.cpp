#include <iostream>
#include <regex>

int main()
{
    std::regex_traits<char> traits;
    std::cout << "translate('a') == 'a': " << (traits.translate('a') == 'a') << '\n'
              << "translate_nocase('A') == translate_nocase('a'): "
              << (traits.translate_nocase('A') == traits.translate_nocase('a')) << '\n';
}
