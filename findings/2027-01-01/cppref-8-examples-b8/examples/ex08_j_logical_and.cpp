#include <functional>
#include <iostream>

int main()
{
    std::logical_and<> la;                 // transparent (C++14)
    std::cout << std::boolalpha
              << "la(true, true)  = " << la(true, true) << '\n'
              << "la(true, false) = " << la(true, false) << '\n'
              << "la(false, false) = " << la(false, false) << '\n';
}
