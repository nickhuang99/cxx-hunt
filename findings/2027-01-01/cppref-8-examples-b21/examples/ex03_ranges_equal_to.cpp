#include <functional>
#include <iostream>

int main()
{
    std::ranges::equal_to eq;               // transparent comparison object

    std::cout << std::boolalpha << eq(1, 1) << '\n'    // true
              << eq(1, 2) << '\n';                     // false

    // parameters are deduced from the arguments (is_transparent)
    std::cout << "eq(1, 1.0): " << eq(1, 1.0) << '\n';
}
