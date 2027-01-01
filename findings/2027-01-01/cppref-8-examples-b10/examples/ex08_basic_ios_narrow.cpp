#include <iostream>
#include <locale>

int main()
{
    std::locale::global(std::locale("C"));
    std::cout << "widen('a') == L'a': " << std::boolalpha << (std::wcout.widen('a') == L'a') << '\n';
    std::cout << "narrow(widen('a'), '?') = " << std::wcout.narrow(L'a', '?') << '\n';
    std::cout << "narrow('\\u4e2d', '?') = " << (std::wcout.narrow(L'\u4e2d', '?') == '?') << " (falls back to dfault)\n";
}
