// 12-chunk-outer-iterator: chunk_view::outer-iterator (input-only base) (P2442R1)
#include <ranges>
#include <sstream>
#include <iterator>
#include <cstdio>
int main() {
    auto letters = std::istringstream{"ABCDEFGHIJ"};
    auto chunks = std::ranges::istream_view<char>(letters) | std::views::chunk(4);
    using CV = decltype(chunks);
    using OI = std::ranges::iterator_t<CV>;
    static_assert(std::input_iterator<OI>);
    // outer-iterator compares against default_sentinel (operator==(outer_iterator, default_sentinel))
    static_assert(std::sentinel_for<std::default_sentinel_t, OI>);
    int n = 0;
    for (auto outer = chunks.begin(); outer != std::default_sentinel; ++outer) {
        auto ch = *outer;
        std::printf(" [");
        for (auto inner = ch.begin(); inner != std::default_sentinel; ++inner) std::printf("%c", *inner);
        std::printf("]");
        ++n;
    }
    std::printf(" n=%d\n", n);
    auto letters2 = std::istringstream{"XYZ"};
    auto chunks2 = std::ranges::istream_view<char>(letters2) | std::views::chunk(2);
    for (auto ch : chunks2) { for (auto c : ch) std::printf("%c", c); std::printf("|"); }
    std::printf("\n");
    return 0;
}
