// std::unordered_map deduction guides (C++17, P0433R2). cppreference unordered_map/deduction_guides (1)-(8) since C++17.
#include <unordered_map>
#include <vector>
#include <string>
#include <functional>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    std::vector<std::pair<int, std::string>> v{{1, "a"}, {2, "b"}};
    std::unordered_map g1(v.begin(), v.end());                 // (1)
    static_assert(std::is_same_v<decltype(g1), std::unordered_map<int, std::string>>);
    std::unordered_map g3(v.begin(), v.end(), 16u, std::hash<int>(), std::equal_to<int>(),
                          std::allocator<std::pair<const int, std::string>>());   // (5)
    static_assert(std::is_same_v<decltype(g3), std::unordered_map<int, std::string>>);
    std::unordered_map g4(v.begin(), v.end(), std::allocator<std::pair<const int, std::string>>());   // (4)
    static_assert(std::is_same_v<decltype(g4), std::unordered_map<int, std::string>>);
    std::unordered_map g5(v.begin(), v.end(), 8u, std::hash<int>(),
                          std::allocator<std::pair<const int, std::string>>());   // (3)+(5)
    static_assert(std::is_same_v<decltype(g5), std::unordered_map<int, std::string>>);
    // guide (3): (It, It, size_type, Hash, Alloc) — deduces equal_to
    std::unordered_map g6(v.begin(), v.end(), 8u, std::hash<int>(),
                          std::allocator<std::pair<const int, std::string>>());
    static_assert(std::is_same_v<decltype(g6), std::unordered_map<int, std::string>>);
    printf("sz=%zu %zu %zu %zu %zu\n", g1.size(), g3.size(), g4.size(), g5.size(), g6.size());
    return 0;
}
