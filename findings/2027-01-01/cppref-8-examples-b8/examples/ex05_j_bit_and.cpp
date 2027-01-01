#include <functional>
#include <iostream>

int main()
{
    std::bit_and<> ba;                     // transparent (C++14)
    std::cout << "bit_and(0b1100, 0b1010) = " << ba(0b1100, 0b1010) << '\n'
              << "bit_and(6, 3) = " << ba(6, 3) << '\n';
}
