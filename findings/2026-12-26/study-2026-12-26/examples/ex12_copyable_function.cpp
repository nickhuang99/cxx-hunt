#include <functional>
#include <iostream>

int main()
{
    std::copyable_function<int(int)> f = [](int x) { return x * 2; };
    std::cout << f(21) << '\n';                // 42
    auto g = f;                                // copyable
    std::cout << g(1) << '\n';                 // 2
}
