#include <functional>
#include <iostream>

int main()
{
    std::divides<> d;                      // transparent (C++14)
    std::cout << "3 / 2 = " << d(3, 2) << '\n'
              << "7 / 2 = " << d(7, 2) << '\n';

    std::divides<double> dd;
    std::cout << "7.0 / 2.0 = " << dd(7.0, 2.0) << '\n';
}
