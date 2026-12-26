#include <functional>
#include <iostream>

void print(int x) { std::cout << "value: " << x << '\n'; }

int main()
{
    int n = 7;
    std::reference_wrapper<int> rn = std::ref(n);
    rn.get() = 42;
    std::cout << "n=" << n << '\n';            // 42

    auto f = std::ref(print);
    f(99);                                     // value: 99
}
