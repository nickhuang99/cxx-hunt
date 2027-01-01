#include <functional>
#include <iostream>

int main()
{
    std::logical_not<void> lnot;              // transparent: argument type deduced

    std::cout << std::boolalpha << lnot(true) << '\n'    // false
              << lnot(0) << '\n'                         // true
              << lnot(42) << '\n';                       // false
}
