#include <functional>
#include <iostream>

int main()
{
    std::ranges::less less;
    std::cout << std::boolalpha
              << less(1, 2) << '\n'      // true
              << less(2, 1) << '\n'      // false
              << less(1, 1) << '\n';     // false
}
