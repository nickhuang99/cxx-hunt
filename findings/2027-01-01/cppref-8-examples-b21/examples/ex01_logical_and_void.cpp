#include <functional>
#include <iostream>

int main()
{
    std::logical_and<void> land;              // transparent: arguments deduced

    std::cout << std::boolalpha << std::logical_and<void>{}(true, false) << '\n';

    int a = 0, b = 5;
    std::cout << "land(a, b): " << land(a, b) << '\n';   // returns result of a && b

    // is_transparent lets it be used with heterogeneous functor containers / algorithms
    std::cout << "land(1, 2): " << std::logical_and<void>{}(1, 2) << '\n';
}
