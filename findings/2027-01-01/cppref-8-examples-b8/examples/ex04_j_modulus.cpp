#include <functional>
#include <iostream>

int main()
{
    std::modulus<> mod;                    // transparent (C++14)
    std::cout << "mod(17, 5) = " << mod(17, 5) << '\n'
              << "mod(10, 5) = " << mod(10, 5) << '\n';
}
