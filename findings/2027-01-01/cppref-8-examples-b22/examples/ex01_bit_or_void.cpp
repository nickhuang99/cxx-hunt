#include <functional>
#include <iostream>

int main()
{
    std::bit_or<void> bor;                    // transparent: argument type deduced

    std::cout << "5 | 3 = " << std::bit_or<void>{}(5, 3) << '\n'
              << "bor(8, 1) = " << bor(8, 1) << '\n';
}
