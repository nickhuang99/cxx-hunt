#include <functional>
#include <iostream>

int main()
{
    std::ranges::greater_equal ge;            // transparent comparison object

    std::cout << std::boolalpha << ge(3, 2) << '\n'    // true
              << ge(2, 2) << '\n'                      // true
              << ge(1, 2) << '\n';                     // false

    std::cout << "ge(2, 2.0): " << ge(2, 2.0) << '\n';
}
