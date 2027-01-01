#include <functional>
#include <iostream>

int main()
{
    std::multiplies<> mul;                 // transparent (C++14)
    std::cout << "mul(3, 4) = " << mul(3, 4) << '\n';

    std::multiplies<int> muli;
    std::cout << "multiplies<int>{}(5, 6) = " << muli(5, 6) << '\n';
}
