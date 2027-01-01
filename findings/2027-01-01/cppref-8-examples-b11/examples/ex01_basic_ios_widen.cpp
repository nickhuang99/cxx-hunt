#include <iostream>
#include <locale>

int main()
{
    std::locale::global(std::locale("C"));
    wchar_t w = std::wcout.widen('a');     // converts char to the stream's character type
    std::cout << "widen('a') == L'a': " << std::boolalpha << (w == L'a') << '\n'
              << "widen('a') as int: " << int(w) << '\n';
}
