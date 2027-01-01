#include <functional>
#include <iostream>

int main()
{
    std::minus<> sub;                      // transparent (C++14)
    std::cout << "sub(5, 3) = " << sub(5, 3) << '\n'
              << "sub(3, 5) = " << sub(3, 5) << '\n';
}
