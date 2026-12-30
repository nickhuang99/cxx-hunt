// P2321R2: views::zip / zip_view
#include <ranges>
#include <vector>
#include <array>
#include <cstdio>
#include <tuple>

int main() {
    std::vector<int> a{1, 2, 3, 4};
    std::vector<char> b{'w', 'x', 'y', 'z'};
    std::array<int, 2> c{9, 8};
    auto z = std::views::zip(a, b);
    static_assert(std::ranges::sized_range<decltype(z)>);
    static_assert(std::ranges::common_range<decltype(z)>);
    static_assert(std::ranges::random_access_range<decltype(z)>);
    int s = 0;
    for (auto&& [x, y] : z) { s += x * (y - 'a'); }
    std::printf("%zu %d ", z.size(), s);
    auto z3 = std::views::zip(a, b, c);          // stops at shortest (2)
    std::printf("z3=%zu ", z3.size());
    auto t = z3[1];
    std::printf("%d,%c,%d ", std::get<0>(t), std::get<1>(t), std::get<2>(t));
    // empty zip = zip of no ranges over a single range
    auto z1 = std::views::zip(a);
    int n = 0;
    for (auto&& x : z1) { (void)x; ++n; }
    std::printf("n=%d %d\n", n, (int)(z.begin() + 2 == z.end() - 2));
    return 0;
}
