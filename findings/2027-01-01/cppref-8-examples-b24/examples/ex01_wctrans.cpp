#include <cwctype>
#include <iostream>

int main()
{
    std::wctrans_t up = std::wctrans("toupper");
    std::wctrans_t lo = std::wctrans("tolower");

    std::wcout << static_cast<wchar_t>(std::towctrans(L'a', up)) << L' '
               << static_cast<wchar_t>(std::towctrans(L'A', lo)) << L'\n';

    if (std::wctrans("nonexistent") == 0)
        std::wcout << L"unknown mapping name -> null\n";
}
