// positive half of the set deduction guide set (all four guides, WITHOUT the 4-arg defaulted form)
#include <functional>
#include <iostream>
#include <set>
#include <type_traits>
#include <vector>
int main() {
    std::set s1{3, 1, 2, 2};
    static_assert(std::is_same_v<decltype(s1), std::set<int>>);
    std::vector<int> v{5, 4, 4, 6};
    std::set s2(v.begin(), v.end());
    static_assert(std::is_same_v<decltype(s2), std::set<int>>);
    std::set s3(v.begin(), v.end(), std::greater<int>());
    static_assert(std::is_same_v<decltype(s3), std::set<int, std::greater<int>>>);
    std::set s4({1, 2, 2}, std::greater<int>());
    static_assert(std::is_same_v<decltype(s4), std::set<int, std::greater<int>>>);
    std::vector<long> wl{7, 8};
    std::set s5(wl.begin(), wl.end(), std::allocator<long>());
    static_assert(std::is_same_v<decltype(s5), std::set<long, std::less<long>, std::allocator<long>>>);
    std::cout << "s1=" << s1.size() << " s2=" << s2.size() << " s3front=" << *s3.begin()
              << " s4front=" << *s4.begin() << " s5=" << s5.size() << '\n';
    return 0;
}
