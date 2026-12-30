// P2321R2: views::pairwise — alias for adjacent<2> (tuple of 2 references)
#include <ranges>
#include <vector>
#include <type_traits>
#include <tuple>
#include <cstdio>

int main() {
    std::vector<int> c{10, 20, 30};
    auto p = std::views::pairwise(c);
    static_assert(std::is_same_v<std::ranges::range_reference_t<decltype(p)>, std::tuple<int&, int&>>);
    static_assert(std::is_same_v<std::ranges::range_value_t<decltype(p)>, std::tuple<int, int>>);
    static_assert(std::ranges::sized_range<decltype(p)>);
    std::printf("%zu: ", p.size());
    for (auto&& t : p) std::printf("%d,%d ", std::get<0>(t), std::get<1>(t));
    std::printf("| ");
    // same as adjacent<2>
    auto a2 = std::views::adjacent<2>(c);
    static_assert(std::is_same_v<std::ranges::range_reference_t<decltype(p)>, std::ranges::range_reference_t<decltype(a2)>>);
    // single-element range -> empty pairwise
    std::vector<int> one{1};
    int n = 0;
    for (auto&& t : std::views::pairwise(one)) { (void)t; ++n; }
    std::printf("one_n=%d total=%d\n", n, (int)(p.size() + 0));
    return 0;
}
