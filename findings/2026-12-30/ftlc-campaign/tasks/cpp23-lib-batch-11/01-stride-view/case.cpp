// 01-stride-view: std::ranges::stride_view / views::stride (P1899R3)
#include <ranges>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    auto st = std::views::stride(v, 3);
    std::printf("stride3:");
    for (int x : st) std::printf(" %d", x);
    std::printf(" size=%zu", (size_t)std::ranges::size(st));
    static_assert(std::ranges::random_access_range<decltype(st)>);
    static_assert(std::ranges::sized_range<decltype(st)>);
    static_assert(std::same_as<std::ranges::range_reference_t<decltype(st)>, int&>);
    // indexing + reverse + arithmetic
    std::printf(" [2]=%d", st[2]);
    std::printf(" last=%d", st.back());
    std::printf(" diff=%td", st.end() - st.begin());
    // stride 1 and stride > size
    auto s1 = std::views::stride(v, 1);
    std::printf(" s1=%zu first1=%d", (size_t)std::ranges::size(s1), *s1.begin());
    auto sbig = std::views::stride(v, 20);
    std::printf(" big=%zu", (size_t)std::ranges::size(sbig));
    std::printf(" bigempty=%d", (int)(sbig.begin() == sbig.end()));
    // stride over an empty range
    std::vector<int> e;
    auto se = std::views::stride(e, 2);
    std::printf(" empty=%zu", (size_t)std::ranges::size(se));
    // composition: iota | stride | transform
    auto comp = std::views::iota(1, 10) | std::views::stride(4) | std::views::transform([](int x) { return x * 10; });
    std::printf(" comp:");
    for (int x : comp) std::printf(" %d", x);
    // view type is a view + not borrowed, stride(0) precondition violation not tested
    static_assert(std::ranges::view<decltype(st)>);
    std::printf("\n");
    return 0;
}
