// P2442R1: views::slide / slide_view (sliding window of width N, N>=1)
#include <ranges>
#include <vector>
#include <cstdio>

int main() {
    std::vector<int> v{1, 2, 3, 4, 5};
    auto sl = v | std::views::slide(3);
    static_assert(std::ranges::sized_range<decltype(sl)>);
    static_assert(std::ranges::common_range<decltype(sl)>);
    std::printf("slide=%zu: ", sl.size());
    for (auto&& w : sl) {
        for (int x : w) std::printf("%d", x);
        std::printf(",");
    }
    std::printf("| ");
    // slide(1) == original elements; slide(n>len) => empty
    auto s1 = v | std::views::slide(1);
    std::printf("s1=%zu ", s1.size());
    auto s9 = v | std::views::slide(9);
    std::printf("s9=%d ", (int)s9.empty());
    // random access window indexing + inner random access
    std::printf("w1=[%d,%d,%d] wide=%d ", sl[1][0], sl[1][1], sl[1][2], (int)std::ranges::random_access_range<decltype(sl[0])>);
    // slide over iota
    auto si = std::views::iota(0, 5) | std::views::slide(2);
    for (auto&& w : si) std::printf("%d%d;", w[0], w[1]);
    std::printf("\n");
    return 0;
}
