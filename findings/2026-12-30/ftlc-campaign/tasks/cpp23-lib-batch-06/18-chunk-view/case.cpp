// P2443R1: views::chunk / chunk_view (split a range into N-sized blocks)
#include <ranges>
#include <vector>
#include <cstdio>

int main() {
    std::vector<int> v{1, 2, 3, 4, 5, 6, 7};
    auto ch = v | std::views::chunk(3);
    static_assert(std::ranges::sized_range<decltype(ch)>);
    std::printf("chunk=%zu: ", ch.size());
    for (auto&& blk : ch) {
        for (int x : blk) std::printf("%d", x);
        std::printf(",");
    }
    std::printf("| ");
    // last block shorter; blocks preserve size; random-access indexing of blocks
    std::printf("lastsz=%zu first=%zu ", ch[2].size(), ch[0].size());
    // input-range (single pass) chunk: filter chain is forward, transform+take is input-ish
    auto ch2 = std::views::iota(0, 6) | std::views::filter([](int x) { return x % 2 == 0; }) | std::views::chunk(2);
    for (auto&& blk : ch2) { for (int x : blk) std::printf("%d", x); std::printf(";"); }
    std::printf("| ");
    // chunk(10) over 3 elements => single block of 3
    std::vector<int> three{1, 2, 3};
    auto ch3 = three | std::views::chunk(10);
    std::printf("one=%zu\n", ch3.size());
    return 0;
}
