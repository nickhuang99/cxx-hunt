#include <functional>
#include <iostream>

int main()
{
    std::bit_xor<> bx;                     // transparent (C++14)
    std::cout << "bit_xor(0b1100, 0b1010) = " << bx(0b1100, 0b1010) << '\n'
              << "bit_xor(6, 3) = " << bx(6, 3) << '\n';
}
