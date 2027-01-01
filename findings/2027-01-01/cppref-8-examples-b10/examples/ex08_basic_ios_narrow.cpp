#include <iostream>
#include <locale>

int main()
{
    std::locale::global(std::locale("C"));

    // narrow converts a locale-specific character to its standard char equivalent
    char a = std::wcout.narrow(L'a', '?');
    std::cout << "narrow(L'a', '?') = '" << a << "'\n";

    // if no conversion can be performed, dfault is returned
    char c = std::wcout.narrow(L'\u4e2d', '?');   // not representable in the "C" locale
    std::cout << "narrow(L'\\u4e2d', '?') == '?': " << std::boolalpha << (c == '?') << '\n';
    char d = std::wcout.narrow(L'\u4e2d', '#');
    std::cout << "with dfault '#': " << (d == '#') << '\n';
}
