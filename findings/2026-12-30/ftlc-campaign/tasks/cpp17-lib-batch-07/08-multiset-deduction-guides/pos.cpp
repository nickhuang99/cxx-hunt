#include <functional>
#include <iostream>
#include <set>
#include <type_traits>
#include <vector>
int main() {
    std::multiset m1{3, 1, 2, 2};
    static_assert(std::is_same_v<decltype(m1), std::multiset<int>>);
    std::vector<int> v{5, 4, 4, 6};
    std::multiset m2(v.begin(), v.end());
    static_assert(std::is_same_v<decltype(m2), std::multiset<int>>);
    std::multiset m3(v.begin(), v.end(), std::greater<int>());
    static_assert(std::is_same_v<decltype(m3), std::multiset<int, std::greater<int>>>);
    std::multiset m4({1, 2, 2}, std::greater<int>());
    static_assert(std::is_same_v<decltype(m4), std::multiset<int, std::greater<int>>>);
    std::cout << "m1=" << m1.size() << " m2=" << m2.size() << " m3front=" << *m3.begin()
              << " m4=" << m4.size() << '\n';
    return 0;
}
