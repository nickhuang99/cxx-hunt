// P2164R9: views::enumerate / enumerate_view — (index, value) pairs
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>

int main() {
    std::vector<char> v{'a', 'b', 'c'};
    auto e = v | std::views::enumerate;
    static_assert(std::ranges::sized_range<decltype(e)>);
    static_assert(std::ranges::common_range<decltype(e)>);
    static_assert(std::ranges::random_access_range<decltype(e)>);
    for (auto [i, c] : e) std::printf("%zu%c ", i, c);
    std::printf("| ");
    // tuple_element of the reference type is pair<size_t, ref>
    static_assert(std::is_same_v<std::tuple_element_t<0, std::ranges::range_reference_t<decltype(e)>>, long> ||
                  std::is_same_v<std::tuple_element_t<0, std::ranges::range_reference_t<decltype(e)>>, unsigned long>);
    // transform + filter composition, and size/index access
    auto f = std::views::iota(0, 5) | std::views::filter([](int x) { return x % 2 == 0; }) | std::views::enumerate;
    for (auto&& [i, x] : f) std::printf("%lld:%d ", (long long)i, x);
    std::printf("| ");
    auto back = e.back();
    std::printf("%lld %d n=%zu\n", (long long)std::get<0>(back), (int)std::get<1>(back), e.size());
    return 0;
}
