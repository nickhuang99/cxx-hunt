// std::map deduction guides (C++17, P0433R2). cppreference container/map/deduction_guides:
// (1) (It, It, Comp=, Alloc=)  (2) (initializer_list<pair<Key,T>>, Comp=, Alloc=)
// (3) (It, It, Alloc)          (4) (initializer_list, Alloc)
#include <cstdio>
#include <map>
#include <vector>
#include <string>
#include <functional>
#include <memory>
#include <type_traits>
int main() {
    using P = std::pair<int, std::string>;
    using CP = std::pair<const int, std::string>;
    std::vector<P> v{{1, "a"}, {2, "b"}};
    std::map g1(v.begin(), v.end());                                       // (1)
    static_assert(std::is_same_v<decltype(g1), std::map<int, std::string>>);
    std::map g2({P{3, "c"}}, std::greater<int>());                          // (2)
    static_assert(std::is_same_v<decltype(g2), std::map<int, std::string, std::greater<int>>>);
    std::map g3(v.begin(), v.end(), std::allocator<CP>());                 // (3)
    static_assert(std::is_same_v<decltype(g3), std::map<int, std::string>>);
    std::map g4({P{4, "d"}}, std::allocator<CP>());                        // (4)
    static_assert(std::is_same_v<decltype(g4), std::map<int, std::string>>);
    // cppreference example form: braced initializer list of deduced pairs
    std::map g5 = {std::pair{"foo", 2}, {"bar", 3}};
    printf("sizes=%zu %zu %zu %zu %zu g2first=%d g2val=%s\n", g1.size(), g2.size(), g3.size(), g4.size(), g5.size(), g2.begin()->first, g2.begin()->second.c_str());
    return 0;
}
