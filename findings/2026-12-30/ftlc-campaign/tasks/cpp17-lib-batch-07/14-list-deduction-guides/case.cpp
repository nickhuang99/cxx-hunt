// deduction guide for std::list — P0433R2 (C++17), cppreference container/list/deduction_guides
#include <iostream>
#include <list>
#include <type_traits>
#include <vector>
int main() {
    std::vector<int> v{1, 2, 2, 3};
    std::list l(v.begin(), v.end());                          // (1) iterator range
    static_assert(std::is_same_v<decltype(l), std::list<int>>);
    std::allocator<int> al;
    std::list l2(v.begin(), v.end(), al);                     // (1) with Alloc
    static_assert(std::is_same_v<decltype(l2), std::list<int, std::allocator<int>>>);
    std::list l3(std::list<double>{1.5, 2.5});                // copy deduction candidate
    static_assert(std::is_same_v<decltype(l3), std::list<double>>);
    int s = 0; for (int y : l) s += y;
    std::cout << "l=" << l.size() << " sum=" << s << " l2=" << l2.size()
              << " l3front=" << l3.front() << '\n';
    return 0;
}
