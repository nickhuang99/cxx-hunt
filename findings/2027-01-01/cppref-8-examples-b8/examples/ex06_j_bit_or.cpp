#include <functional>
#include <iostream>

int main()
{
    std::bit_or<> bo;                      // transparent (C++14)
    std::cout << "bit_or(0b1100, 0b1010) = " << bo(0b1100, 0b1010) << '\n'
              << "bit_or(6, 3) = " << bo(6, 3) << '\n';
}
