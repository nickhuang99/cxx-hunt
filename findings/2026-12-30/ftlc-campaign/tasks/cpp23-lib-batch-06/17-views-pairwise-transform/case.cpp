// P2321R2: views::pairwise_transform — adjacent_transform<2, F>
#include <ranges>
#include <vector>
#include <type_traits>
#include <cstdio>

int main() {
    std::vector<int> c{10, 20, 30};
    auto pt = std::views::pairwise_transform(c, [](int x, int y) { return y - x; });
    static_assert(std::is_same_v<std::ranges::range_reference_t<decltype(pt)>, int>);
    static_assert(std::ranges::input_range<decltype(pt)> && std::ranges::view<decltype(pt)>);
    static_assert(std::ranges::sized_range<decltype(pt)>);
    std::printf("%zu: ", pt.size());
    for (int x : pt) std::printf("%d ", x);
    std::printf("| ");
    auto pt2 = std::views::pairwise_transform(std::views::iota(1, 5), [](int x, int y) { return x * y; });
    for (int x : pt2) std::printf("%d ", x);
    std::printf("| ");
    // range with 1 element => empty
    std::vector<int> one{7};
    std::printf("one=%d\n", (int)std::ranges::empty(std::views::pairwise_transform(one, [](int a, int b) { return a + b; })));
    return 0;
}
