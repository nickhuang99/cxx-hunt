// deduction guides for std::multiset — P0433R2 (C++17), cppreference container/multiset/deduction_guides
#include <functional>
#include <iostream>
#include <set>
#include <type_traits>
#include <vector>
int main() {
    std::multiset m1{3, 1, 2, 2};                             // (2) initializer_list<Key>, duplicates kept
    static_assert(std::is_same_v<decltype(m1), std::multiset<int>>);
    std::vector<int> v{5, 4, 4, 6};
    std::multiset m2(v.begin(), v.end());                     // (1) iterator range
    static_assert(std::is_same_v<decltype(m2), std::multiset<int>>);
    std::multiset m3(v.begin(), v.end(), std::greater<int>()); // (1) with Comp
    static_assert(std::is_same_v<decltype(m3), std::multiset<int, std::greater<int>>>);
    std::multiset m4({1, 2, 2}, std::greater<int>());          // (2) with Comp
    static_assert(std::is_same_v<decltype(m4), std::multiset<int, std::greater<int>>>);
    std::cout << "m1=" << m1.size() << " m2=" << m2.size() << " m3front=" << *m3.begin()
              << " m4=" << m4.size() << '\n';
    // guide (1) with BOTH defaults supplied explicitly: (InputIt, InputIt, Comp, Alloc)
    std::multiset m6(v.begin(), v.end(), std::greater<int>(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(m6), std::multiset<int, std::greater<int>, std::allocator<int>>>);
    std::cout << "m6=" << m6.size() << " m6_first=" << *m6.begin() << '\n';
    return 0;
}
