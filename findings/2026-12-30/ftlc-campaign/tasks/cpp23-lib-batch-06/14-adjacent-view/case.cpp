// P2321R2: views::adjacent / adjacent_view<N>
#include <ranges>
#include <vector>
#include <array>
#include <cstdio>
#include <tuple>

int main() {
    std::vector<int> c{10, 20, 30, 40};
    auto a2 = std::views::adjacent<2>(c);
    static_assert(std::ranges::sized_range<decltype(a2)>);
    static_assert(std::ranges::common_range<decltype(a2)>);
    std::printf("%zu: ", a2.size());
    for (auto&& t : a2) std::printf("%d+%d ", std::get<0>(t), std::get<1>(t));
    std::printf("| ");
    auto a3 = std::views::adjacent<3>(c);
    std::printf("a3=%zu ", a3.size());
    for (auto&& t : a3) std::printf("%d%d%d ", std::get<0>(t), std::get<1>(t), std::get<2>(t));
    std::printf("| ");
    // N > range length => empty adjacent_view
    std::vector<int> two{1, 2};
    auto a5 = std::views::adjacent<5>(two);
    std::printf("empty=%d ", (int)a5.empty());
    // tuple_element type check: tuple<int&, int&>
    static_assert(std::is_same_v<std::ranges::range_reference_t<decltype(a2)>, std::tuple<int&, int&>>);
    static_assert(std::is_same_v<std::ranges::range_value_t<decltype(a2)>, std::tuple<int, int>>);
    // random access indexing
    std::printf("idx1=%d,%d\n", std::get<0>(a2[1]), std::get<1>(a2[1]));
    return 0;
}
