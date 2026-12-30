// deduction guides for std::set — P0433R2 (C++17), cppreference container/set/deduction_guides
// Guides (1)-(4): the 4-argument overload set(InputIt, InputIt, Comp, Alloc) is guide (1) with defaults.
#include <functional>
#include <iostream>
#include <set>
#include <type_traits>
#include <vector>
int main() {
    std::set s1{3, 1, 2, 2};                                  // (2) initializer_list<Key>
    static_assert(std::is_same_v<decltype(s1), std::set<int>>);
    std::vector<int> v{5, 4, 4, 6};
    std::set s2(v.begin(), v.end());                           // (1) InputIt, InputIt
    static_assert(std::is_same_v<decltype(s2), std::set<int>>);
    std::set s3(v.begin(), v.end(), std::greater<int>());      // (1) InputIt, InputIt, Comp
    static_assert(std::is_same_v<decltype(s3), std::set<int, std::greater<int>>>);
    std::set s4({1, 2, 2}, std::greater<int>());               // (2) initializer_list, Comp
    static_assert(std::is_same_v<decltype(s4), std::set<int, std::greater<int>>>);
    std::vector<long> wl{7, 8};
    std::set s5(wl.begin(), wl.end(), std::allocator<long>()); // (3) InputIt, InputIt, Alloc
    static_assert(std::is_same_v<decltype(s5), std::set<long, std::less<long>, std::allocator<long>>>);
    std::cout << "s1=" << s1.size() << " s2=" << s2.size() << " s3front=" << *s3.begin()
              << " s4front=" << *s4.begin() << " s5=" << s5.size() << '\n';
    // guide (1) with BOTH defaults supplied explicitly: (InputIt, InputIt, Comp, Alloc)
    std::set s6(v.begin(), v.end(), std::greater<int>(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(s6), std::set<int, std::greater<int>, std::allocator<int>>>);
    std::cout << "s6_size=" << s6.size() << " s6_first=" << *s6.begin() << '\n';
    return 0;
}
