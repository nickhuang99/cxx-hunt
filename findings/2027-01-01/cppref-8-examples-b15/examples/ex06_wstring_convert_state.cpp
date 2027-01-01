#include <codecvt>
#include <cwchar>
#include <iostream>
#include <locale>
#include <string>

int main()
{
    // (wstring_convert is deprecated since C++17, still available)
    std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
    std::string bytes = conv.to_bytes(L"hi");

    // state() returns the current conversion state (std::mbstate_t)
    auto st = conv.state();
    std::cout << std::boolalpha
              << "bytes = '" << bytes << "'\n"
              << "state() is in the initial state (mbsinit): " << (std::mbsinit(&st) != 0) << '\n';
}
