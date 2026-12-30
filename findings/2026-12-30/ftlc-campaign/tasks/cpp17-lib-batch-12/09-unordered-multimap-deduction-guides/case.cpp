// std::unordered_multimap deduction guides (C++17, P0433R2)
// cppreference container/unordered_multimap/deduction_guides: (1)-(8) C++17, (9)-(12) from_range C++23
#include <cstdio>
#include <unordered_map>
#include <vector>
#include <string>
#include <functional>
#include <memory>
#include <type_traits>
struct H { std::size_t operator()(int x) const { return (std::size_t)x; } };
int main() {
    using P = std::pair<int, std::string>;
    using CP = std::pair<const int, std::string>;
    std::vector<P> v{{1, "a"}, {1, "b"}};
    std::unordered_multimap g1(v.begin(), v.end());                                  // (1)
    static_assert(std::is_same_v<decltype(g1), std::unordered_multimap<int, std::string>>);
    std::unordered_multimap g2({P{1, "a"}}, 0);                                       // (2)
    static_assert(std::is_same_v<decltype(g2), std::unordered_multimap<int, std::string>>);
    std::unordered_multimap g3(v.begin(), v.end(), 0, std::allocator<CP>());          // (3)
    static_assert(std::is_same_v<decltype(g3), std::unordered_multimap<int, std::string>>);
    std::unordered_multimap g4(v.begin(), v.end(), std::allocator<CP>());             // (4)
    static_assert(std::is_same_v<decltype(g4), std::unordered_multimap<int, std::string>>);
    std::unordered_multimap g5(v.begin(), v.end(), 0, H{}, std::allocator<CP>());     // (5)
    static_assert(std::is_same_v<decltype(g5), std::unordered_multimap<int, std::string, H>>);
    std::unordered_multimap g6({P{1, "a"}}, 0, std::allocator<CP>());                 // (6)
    static_assert(std::is_same_v<decltype(g6), std::unordered_multimap<int, std::string>>);
    std::unordered_multimap g7({P{1, "a"}}, std::allocator<CP>());                    // (7)
    static_assert(std::is_same_v<decltype(g7), std::unordered_multimap<int, std::string>>);
    std::unordered_multimap g8({P{1, "a"}}, 0, H{}, std::allocator<CP>());            // (8)
    static_assert(std::is_same_v<decltype(g8), std::unordered_multimap<int, std::string, H>>);
    printf("sizes=%zu %zu %zu %zu %zu %zu %zu %zu\n", g1.size(), g2.size(), g3.size(), g4.size(), g5.size(), g6.size(), g7.size(), g8.size());
    return 0;
}
