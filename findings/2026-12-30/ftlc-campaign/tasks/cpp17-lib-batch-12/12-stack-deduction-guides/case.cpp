// std::stack deduction guides (C++17 P0433R2; guides (3),(4) It/It are C++23 per cppreference)
// cppreference container/stack/deduction_guides: (1) stack(Container), (2) stack(Container, Alloc) -- C++17
#include <cstdio>
#include <stack>
#include <vector>
#include <deque>
#include <memory>
#include <type_traits>
int main() {
    std::vector<int> v{1, 2, 3};
    std::stack s1(v);                                   // (1)
    static_assert(std::is_same_v<decltype(s1), std::stack<int, std::vector<int>>>);
    std::stack s2(v, std::allocator<int>());            // (2)
    static_assert(std::is_same_v<decltype(s2), std::stack<int, std::vector<int>>>);
    std::deque<int> d{9};
    std::stack s3(d);                                   // (1) with a deque container
    static_assert(std::is_same_v<decltype(s3), std::stack<int, std::deque<int>>>);
    printf("sizes=%zu %zu %zu top=%d\n", s1.size(), s2.size(), s3.size(), s1.top());
    // negative: braced list alone has no type (neg1.cpp)
    return 0;
}
