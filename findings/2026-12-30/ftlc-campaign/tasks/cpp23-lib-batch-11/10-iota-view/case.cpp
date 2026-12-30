// 10-iota-view: std::ranges::iota_view / views::iota (C++20, P2325R3 + LWG4096 C++23 fixes)
#include <ranges>
#include <cstdio>
#include <string>
int main() {
    auto io = std::views::iota(1, 6);
    std::printf("iota:");
    for (int x : io) std::printf(" %d", x);
    std::printf(" size=%zd", io.size());
    static_assert(std::ranges::random_access_range<decltype(io)>);
    static_assert(std::ranges::sized_range<decltype(io)>);
    static_assert(std::same_as<std::ranges::range_value_t<decltype(io)>, int>);
    // infinite iota -> take
    auto inf = std::views::iota(10) | std::views::take(4);
    std::printf(" inf:");
    for (int x : inf) std::printf(" %d", x);
    // iota with empty range
    auto ie = std::views::iota(3, 3);
    std::printf(" empty=%d", (int)ie.empty());
    // returned value is not copy-assignable (LWG 4096: iota_view not the copyable issue) — check copy ctor
    static_assert(std::is_copy_constructible_v<decltype(io)>);
    // iota_view with unsigned & char types
    char cs[2] = { 'a', 'b' };
    auto ic = std::views::iota('a', 'd');
    std::printf(" char=%c%zu", *ic.begin(), (size_t)std::ranges::distance(ic));
    (void)cs;
    // views::iota over a subrange of ints, last element excluded
    std::printf(" last=%d", *std::ranges::prev(io.end()));
    std::printf("\n");
    return 0;
}
