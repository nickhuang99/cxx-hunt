#include <functional>
#include <iostream>
#include <string>

int main()
{
    std::ranges::greater greater;
    std::cout << std::boolalpha
              << greater(2, 1) << '\n'                // true
              << greater(std::string{"b"}, "a") << '\n'  // true
              << greater(1, 1) << '\n';               // false
}
