// 11-contiguous-range: std::ranges::contiguous_range concept (cppreference example probes)
#include <ranges>
#include <vector>
#include <array>
#include <deque>
#include <list>
#include <set>
#include <string>
#include <string_view>
#include <span>
#include <valarray>
#include <cstdio>
template<class R> concept CR = std::ranges::contiguous_range<R>;
int main() {
    int a[4];
    static_assert(CR<std::vector<int>>);
    static_assert(!CR<std::vector<bool>>);
    static_assert(!CR<std::deque<int>>);
    static_assert(CR<std::valarray<int>>);
    static_assert(CR<decltype(a)>);
    static_assert(!CR<std::list<int>>);
    static_assert(!CR<std::set<int>>);
    static_assert(CR<std::array<std::list<int>, 42>>);
    static_assert(CR<std::string_view>);
    static_assert(CR<std::span<const int>>);
    static_assert(CR<std::string>);
    static_assert(CR<std::ranges::subrange<int*>>);
    static_assert(CR<std::ranges::subrange<std::vector<int>::iterator>>);
    static_assert(!CR<std::ranges::subrange<std::list<int>::iterator>>);
    std::printf("ok %d %d %d\n", (int)CR<std::string>, (int)CR<std::valarray<int>>, (int)CR<std::vector<bool>>);
    return 0;
}
