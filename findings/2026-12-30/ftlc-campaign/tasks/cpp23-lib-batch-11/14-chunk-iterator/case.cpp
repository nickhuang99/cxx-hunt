// 14-chunk-iterator: chunk_view<V>::iterator for forward ranges (P2442R1)
#include <ranges>
#include <vector>
#include <list>
#include <iterator>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 4, 5, 6, 7};
    auto ch = v | std::views::chunk(3);
    using CV = decltype(ch);
    using IT = std::ranges::iterator_t<CV>;
    static_assert(std::random_access_iterator<IT>);
    static_assert(std::ranges::random_access_range<CV>);
    static_assert(std::forward_iterator<IT>);
    static_assert(std::ranges::sized_range<CV>);
    std::printf("size=%zu:", (size_t)std::ranges::size(ch));
    for (auto c : ch) { std::printf(" ["); for (int x : c) std::printf("%d", x); std::printf("]"); }
    auto it = ch.begin();
    std::printf(" it[1][2]=%d", it[1][2]);
    std::printf(" dist=%td", ch.end() - ch.begin());
    std::list<int> l{1, 2, 3, 4, 5};
    auto lc = l | std::views::chunk(2);
    static_assert(std::bidirectional_iterator<std::ranges::iterator_t<decltype(lc)>>);
    auto lit = lc.begin();
    ++lit; --lit;
    std::printf(" bidir_first=%d", *(*lit).begin());
    std::printf(" nchunks=%zu\n", (size_t)std::ranges::distance(lc));
    return 0;
}
