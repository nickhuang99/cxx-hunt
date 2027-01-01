#include <functional>
#include <iostream>

int main()
{
    std::bit_xor<void> bxor;                  // transparent: argument type deduced

    std::cout << "5 ^ 3 = " << std::bit_xor<void>{}(5, 3) << '\n'
              << "bxor(7, 7) = " << bxor(7, 7) << '\n';
}
