// 13-chunk-inner-iterator: chunk_view<V>::inner-iterator (input-only base) (P2442R1)
#include <ranges>
#include <sstream>
#include <iterator>
#include <cstdio>
int main() {
    auto s = std::istringstream{"ABCDEFGHIJ"};
    auto chunks = std::ranges::istream_view<char>(s) | std::views::chunk(4);
    int n = 0;
    for (auto ch : chunks) {
        auto it = ch.begin();
        using II = decltype(it);
        static_assert(std::input_iterator<II>);
        static_assert(!std::forward_iterator<II>);
        std::printf("[%c", *it);
        ++it;
        std::printf("%c]", *it);
        ++n;
    }
    std::printf(" n=%d\n", n);
    auto s2 = std::istringstream{"ABCDEFG"};
    auto ch2 = std::ranges::istream_view<char>(s2) | std::views::chunk(3);
    std::printf("len:");
    for (auto ch : ch2) {
        int k = 0;
        for (auto it = ch.begin(); it != std::default_sentinel; ++it) ++k;
        std::printf(" %d", k);
    }
    std::printf("\n");
    return 0;
}
