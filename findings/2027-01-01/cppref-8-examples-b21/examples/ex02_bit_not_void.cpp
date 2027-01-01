#include <functional>
#include <iostream>

int main()
{
    std::bit_not<void> bnot;                  // transparent: argument type deduced

    std::cout << "~0u = " << std::bit_not<void>{}(0u) << '\n'
              << "~0  = " << bnot(0) << '\n';
}
