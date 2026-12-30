// std::unordered_multiset deduction guides (C++17, P0433R2)
// cppreference container/unordered_multiset/deduction_guides: guides (1)-(6) (C++17), (7)-(10) from_range (C++23)
#include <cstdio>
#include <unordered_set>
#include <vector>
#include <functional>
#include <memory>
#include <type_traits>
struct H { std::size_t operator()(int x) const { return (std::size_t)x; } };
int main() {
    std::vector<int> v{1, 2, 2, 3};
    std::unordered_multiset g1(v.begin(), v.end());                                     // (1) defaults
    static_assert(std::is_same_v<decltype(g1), std::unordered_multiset<int>>);
    std::unordered_multiset g2({1, 2, 2});                                             // (2) initializer_list
    static_assert(std::is_same_v<decltype(g2), std::unordered_multiset<int>>);
    std::unordered_multiset g3(v.begin(), v.end(), 0, std::allocator<int>());           // (3) (It,It,size,Alloc)
    static_assert(std::is_same_v<decltype(g3), std::unordered_multiset<int>>);
    std::unordered_multiset g4(v.begin(), v.end(), 0, H{}, std::allocator<int>());     // (4) (It,It,size,Hash,Alloc)
    static_assert(std::is_same_v<decltype(g4), std::unordered_multiset<int, H>>);
    std::unordered_multiset g5({1, 2}, 0, std::allocator<int>());                       // (5) (il,size,Alloc)
    static_assert(std::is_same_v<decltype(g5), std::unordered_multiset<int>>);
    std::unordered_multiset g6({1, 2}, 0, H{}, std::allocator<int>());                  // (6) (il,size,Hash,Alloc)
    static_assert(std::is_same_v<decltype(g6), std::unordered_multiset<int, H>>);
    printf("sizes=%zu %zu %zu %zu %zu %zu count1=%zu\n", g1.size(), g2.size(), g3.size(), g4.size(), g5.size(), g6.size(), g1.count(1));
    return 0;
}
