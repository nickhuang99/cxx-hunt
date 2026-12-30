// std::deque deduction guides (C++17, P0433R2). cppreference container/deque/deduction_guides: guide (1)
// (InputIt, InputIt, Alloc = Alloc()) -> deque<iter-value-type, Alloc>; guide (2) from_range is C++23.
#include <deque>
#include <vector>
#include <list>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    std::deque g1(v.begin(), v.end());
    static_assert(std::is_same_v<decltype(g1), std::deque<int>>);
    std::deque g2(v.begin(), v.end(), std::allocator<int>());
    static_assert(std::is_same_v<decltype(g2), std::deque<int>>);
    std::list<int> l{4, 5};
    std::deque g3(l.begin(), l.end());
    static_assert(std::is_same_v<decltype(g3), std::deque<int>>);
    // cppreference note: list-initialization phase 1 picks initializer_list ctor -> deque<iterator>
    std::deque y{v.begin(), v.end()};
    static_assert(std::is_same_v<decltype(y), std::deque<std::vector<int>::iterator>>);
    printf("sz=%zu %zu %zu %zu\n", g1.size(), g2.size(), g3.size(), y.size());
    return 0;
}
