// 20-slide-iterator: slide_view<V>::iterator (P2442R1)
#include <ranges>
#include <vector>
#include <list>
#include <iterator>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3, 4, 5};
    auto sl = v | std::views::slide(3);
    using IT = std::ranges::iterator_t<decltype(sl)>;
    static_assert(std::random_access_iterator<IT>);
    static_assert(std::ranges::random_access_range<decltype(sl)>);
    std::printf("size=%zu:", (size_t)std::ranges::size(sl));
    for (auto w : sl) { std::printf(" ["); for (int x : w) std::printf("%d", x); std::printf("]"); }
    auto it = sl.begin();
    std::printf(" it[1][2]=%d", it[1][2]);
    std::printf(" dist=%td", sl.end() - sl.begin());
    std::list<int> l{1, 2, 3, 4};
    auto ls = l | std::views::slide(2);
    static_assert(std::bidirectional_iterator<std::ranges::iterator_t<decltype(ls)>>);
    auto lit = ls.begin(); ++lit; --lit;
    std::printf(" bidi=%d", *(*lit).begin());
    std::printf(" n=%zu\n", (size_t)std::ranges::distance(sl));
    return 0;
}
