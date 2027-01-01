#include <functional>
#include <iostream>

int main()
{
    std::ranges::less_equal le;

    std::cout << std::boolalpha << le(1, 2) << '\n'    // true
              << le(2, 2) << '\n'                      // true
              << le(3, 2) << '\n';                     // false
}
