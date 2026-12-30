// std::priority_queue deduction guides (C++17, P0433R2 + LWG 3506)
// cppreference container/priority_queue/deduction_guides: guides (1)-(6) are C++17,
// (7)-(9) (std::from_range) are C++23.
#include <cstdio>
#include <queue>
#include <vector>
#include <functional>
#include <memory>
#include <type_traits>
int main() {
    std::vector<int> v{1, 5, 3};
    // guide (1): (Comp, Container)
    std::priority_queue g1(std::less<int>(), v);
    static_assert(std::is_same_v<decltype(g1), std::priority_queue<int, std::vector<int>, std::less<int>>>);
    // guide (2): (InputIt, InputIt) with defaulted Comp/Container
    std::priority_queue g2(v.begin(), v.end());
    static_assert(std::is_same_v<decltype(g2), std::priority_queue<int>>);
    // guide (2) with an explicit comparator
    std::priority_queue g2b(v.begin(), v.end(), std::greater<int>());
    static_assert(std::is_same_v<decltype(g2b), std::priority_queue<int, std::vector<int>, std::greater<int>>>);
    // guide (3): (Comp, Container, Alloc) -> value_type/Container/Comp (C++17)
    std::priority_queue g3(std::less<int>(), v, std::allocator<int>());
    static_assert(std::is_same_v<decltype(g3), std::priority_queue<int, std::vector<int>, std::less<int>>>);
    // runtime: both orders really use the given comparator
    std::priority_queue lo(std::greater<int>(), v);   // min-heap
    std::priority_queue hi(std::less<int>(), v);      // max-heap
    std::priority_queue it(v.begin(), v.end());       // default less -> max
    printf("top lo=%d hi=%d it=%d sizes=%zu %zu %zu %zu\n",
           lo.top(), hi.top(), it.top(), g1.size(), g2.size(), g3.size(), g2b.size());
    // negative: (1) with a non-container must not deduce
    // (probe in neg1.cpp)
    return 0;
}
