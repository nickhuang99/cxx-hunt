// 02-cartesian-product-view: std::ranges::cartesian_product_view / views::cartesian_product (P2321R2)
#include <ranges>
#include <array>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    auto x = std::array{1, 2};
    auto y = std::vector{10, 20, 30};
    auto v = std::views::cartesian_product(x, y);
    std::printf("n=%zu:", (size_t)std::ranges::size(v));
    for (auto const& [a, b] : v) std::printf(" (%d,%d)", a, b);
    static_assert(std::ranges::random_access_range<decltype(v)>);
    static_assert(std::ranges::sized_range<decltype(v)>);
    static_assert(std::same_as<std::ranges::range_size_t<decltype(v)>, unsigned long>);
    // indexing (random access) + reverse
    auto it = v.begin();
    std::printf(" | it[3]=(%d,%d)", std::get<0>(it[3]), std::get<1>(it[3]));
    auto last = v.end() - 1;
    std::printf(" last=(%d,%d)", std::get<0>(*last), std::get<1>(*last));
    std::printf(" dist=%td", v.end() - v.begin());
    // 3 ranges, heterogeneous, with a string
    auto z = std::vector<std::string>{"a", "b"};
    int cnt = 0;
    for (auto const& [p, q, r] : std::views::cartesian_product(x, y, z)) { (void)p; (void)q; (void)r; ++cnt; }
    std::printf(" | 3way=%d", cnt);
    // 1 range
    int one = 0;
    for (auto const& t : std::views::cartesian_product(y)) { (void)t; ++one; }
    std::printf(" one=%d", one);
    // empty range in the pack -> empty result
    std::vector<int> e;
    auto ve = std::views::cartesian_product(x, e);
    std::printf(" empty=%zu", (size_t)std::ranges::size(ve));
    // reverse iteration via reversed base
    auto rv = std::views::cartesian_product(x, std::views::reverse(y));
    std::printf(" rev:");
    for (auto const& [a, b] : rv) std::printf(" (%d,%d)", a, b);
    std::printf("\n");
    return 0;
}
