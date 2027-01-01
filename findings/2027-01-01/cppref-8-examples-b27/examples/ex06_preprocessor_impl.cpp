#include <iostream>

#pragma message("a #pragma directive is implementation-defined")

int main()
{
    // __STDC_ISO_10646__ is an implementation-defined macro: non-zero if wchar_t is Unicode
    std::cout << "__cplusplus = " << __cplusplus << '\n'
              << std::boolalpha
              << "__STDC_ISO_10646__ defined and non-zero: " << (__STDC_ISO_10646__ != 0) << '\n';
}
