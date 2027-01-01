#include <functional>
#include <iostream>

int main()
{
    std::ranges::not_equal_to ne;

    std::cout << std::boolalpha << ne(1, 2) << '\n'    // true
              << ne(2, 2) << '\n';                     // false

    std::cout << "ne(1, 1.0): " << ne(1, 1.0) << '\n';
}
