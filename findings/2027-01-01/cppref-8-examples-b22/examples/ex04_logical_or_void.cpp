#include <functional>
#include <iostream>

int main()
{
    std::logical_or<void> lor;                // transparent: argument type deduced

    std::cout << std::boolalpha << lor(false, true) << '\n'    // true
              << lor(0, 0) << '\n';                            // false
}
