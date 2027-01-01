#include <functional>
#include <iostream>

int main()
{
    std::negate<> neg;                     // transparent (C++14)
    std::cout << "neg(5) = " << neg(5) << '\n'
              << "-neg(5) = " << -neg(5) << '\n';

    std::negate<int> negi;
    std::cout << "negate<int>{}(10) = " << negi(10) << '\n';
}
