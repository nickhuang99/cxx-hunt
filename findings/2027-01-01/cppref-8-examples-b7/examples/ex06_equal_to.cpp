#include <functional>
#include <iostream>
#include <string>

int main()
{
    std::equal_to<> eq;                    // transparent (C++14): deduces argument types
    std::cout << std::boolalpha
              << "eq(1, 1) = " << eq(1, 1) << '\n'
              << "eq(1, 2) = " << eq(1, 2) << '\n'
              << "eq(\"ab\"s, \"ab\"s) = " << eq(std::string("ab"), std::string("ab")) << '\n';

    std::equal_to<int> eqi;
    std::cout << "equal_to<int>{}(3, 3) = " << eqi(3, 3) << '\n';
}
