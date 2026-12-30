// deduction guide for std::array — P0433R2 (C++17), cppreference container/array/deduction_guides
#include <array>
#include <iostream>
#include <type_traits>
int main() {
    const int x = 10;
    std::array a{1, 2, 3, 5, x};                  // -> std::array<int, 5>
    static_assert(std::is_same_v<decltype(a), std::array<int, 5>>);
    std::array one{42};                           // sizeof...(U)==0 is well-formed
    static_assert(std::is_same_v<decltype(one), std::array<int, 1>>);
    std::array d{1.5, 2.5};                       // -> std::array<double, 2>
    static_assert(std::is_same_v<decltype(d), std::array<double, 2>>);
    std::array copy = a;                          // copy deduction candidate
    static_assert(std::is_same_v<decltype(copy), std::array<int, 5>>);
    std::cout << "size=" << a.size() << " back=" << a.back() << " one=" << one[0]
              << " d=" << d[1] << " copy_back=" << copy.back() << '\n';
    return 0;
}
