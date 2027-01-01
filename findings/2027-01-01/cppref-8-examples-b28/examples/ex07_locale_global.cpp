#include <iostream>
#include <locale>

int main()
{
    std::cout << "global before: " << std::locale().name() << '\n';
    std::locale::global(std::locale::classic());   // set the global C++ locale
    std::cout << "global after:  " << std::locale().name() << '\n';
}
