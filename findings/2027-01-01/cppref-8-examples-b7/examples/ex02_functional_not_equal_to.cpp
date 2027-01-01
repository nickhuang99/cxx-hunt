#include <functional>
#include <iostream>

int main()
{
    std::not_equal_to<> neq;               // transparent (C++14)
    std::cout << std::boolalpha
              << "neq(1, 1) = " << neq(1, 1) << '\n'
              << "neq(1, 2) = " << neq(1, 2) << '\n';

    std::not_equal_to<int> neqi;
    std::cout << "not_equal_to<int>{}(3, 4) = " << neqi(3, 4) << '\n';
}
