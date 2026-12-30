// deduction guide for std::forward_list — P0433R2 (C++17), cppreference container/forward_list/deduction_guides
#include <forward_list>
#include <iostream>
#include <type_traits>
#include <vector>
int main() {
    std::vector<int> v{1, 2, 2, 3};
    std::forward_list l(v.begin(), v.end());                  // (1) iterator range
    static_assert(std::is_same_v<decltype(l), std::forward_list<int>>);
    std::allocator<int> al;
    std::forward_list l2(v.begin(), v.end(), al);             // (1) with Alloc
    static_assert(std::is_same_v<decltype(l2), std::forward_list<int, std::allocator<int>>>);
    std::forward_list l3(std::forward_list<double>{1.5, 2.5}); // copy deduction candidate
    static_assert(std::is_same_v<decltype(l3), std::forward_list<double>>);
    int s = 0; for (int y : l) s += y;
    std::cout << "l=" << s << " l2_front=" << l2.front()
              << " l3_front=" << l3.front() << '\n';
    return 0;
}
