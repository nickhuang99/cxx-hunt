#include <functional>
#include <iostream>

int main()
{
    std::greater_equal<> ge;               // transparent (C++14)
    std::cout << std::boolalpha
              << "ge(3, 2) = " << ge(3, 2) << '\n'
              << "ge(2, 2) = " << ge(2, 2) << '\n'
              << "ge(1, 2) = " << ge(1, 2) << '\n';
}
