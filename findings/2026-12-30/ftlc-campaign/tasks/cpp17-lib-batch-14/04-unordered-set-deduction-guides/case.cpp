// std::unordered_set deduction guides (C++17, P0433R2). cppreference unordered_set/deduction_guides (1)-(6) since C++17.
#include <unordered_set>
#include <vector>
#include <functional>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    std::unordered_set g1(v.begin(), v.end());
    static_assert(std::is_same_v<decltype(g1), std::unordered_set<int>>);
    std::unordered_set g2{4, 5};
    static_assert(std::is_same_v<decltype(g2), std::unordered_set<int>>);
    std::unordered_set g3(v.begin(), v.end(), 16u, std::hash<int>(), std::equal_to<int>(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(g3), std::unordered_set<int>>);
    std::unordered_set g4(v.begin(), v.end(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(g4), std::unordered_set<int>>);
    std::unordered_set g5({1, 2, 3}, 8u, std::hash<int>(), std::equal_to<int>(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(g5), std::unordered_set<int>>);
    printf("sz=%zu %zu %zu %zu %zu\n", g1.size(), g2.size(), g3.size(), g4.size(), g5.size());
    return 0;
}
