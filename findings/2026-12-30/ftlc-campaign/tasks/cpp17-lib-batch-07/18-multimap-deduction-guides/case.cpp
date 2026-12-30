// deduction guides for std::multimap — P0433R2 (C++17), cppreference container/multimap/deduction_guides
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <type_traits>
#include <vector>
int main() {
    std::vector<std::pair<int, std::string>> v{{1, "a"}, {2, "b"}};
    std::multimap m1(v.begin(), v.end());                      // (1) iterator range
    static_assert(std::is_same_v<decltype(m1), std::multimap<int, std::string>>);
    std::multimap m2{std::pair{1, std::string("a")}, std::pair{1, std::string("aa")}}; // (2)
    static_assert(std::is_same_v<decltype(m2), std::multimap<int, std::string>>);
    std::allocator<std::pair<const int, std::string>> al;
    std::multimap m3(v.begin(), v.end(), al);                  // (3) InputIt, Alloc
    static_assert(std::is_same_v<decltype(m3), std::multimap<int, std::string, std::less<int>,
        std::allocator<std::pair<const int, std::string>>>>);
    std::multimap m4({std::pair{1, std::string("a")}}, al);    // (4) initializer_list, Alloc
    static_assert(std::is_same_v<decltype(m4), std::multimap<int, std::string, std::less<int>,
        std::allocator<std::pair<const int, std::string>>>>);
    std::cout << "m1=" << m1.size() << " m2=" << m2.size() << " m2_first=" << m2.begin()->first
              << " m3=" << m3.size() << " m4=" << m4.size() << '\n';
    // guide (1) with Comp and Alloc: (InputIt, InputIt, Comp, Alloc)
    std::multimap m5(v.begin(), v.end(), std::greater<int>(), al);
    static_assert(std::is_same_v<decltype(m5), std::multimap<int, std::string, std::greater<int>,
        std::allocator<std::pair<const int, std::string>>>>);
    std::cout << "m5=" << m5.size() << " m5_first=" << m5.begin()->first << '\n';
    return 0;
}
