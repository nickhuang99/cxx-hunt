#include <functional>
#include <iostream>

int main()
{
    std::less_equal<> le;                  // transparent (C++14)
    std::cout << std::boolalpha
              << "le(1, 2) = " << le(1, 2) << '\n'
              << "le(2, 2) = " << le(2, 2) << '\n'
              << "le(3, 2) = " << le(3, 2) << '\n';
}
