// P2321R2: views::adjacent_transform / adjacent_transform_view<N, F>
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>

int main() {
    std::vector<int> c{10, 20, 30, 40};
    auto at = std::views::adjacent_transform<2>(c, [](int x, int y) { return x + y; });
    static_assert(std::ranges::sized_range<decltype(at)>);
    static_assert(std::ranges::common_range<decltype(at)>);
    std::printf("%zu: ", at.size());
    for (int x : at) std::printf("%d ", x);
    std::printf("| ");
    auto at3 = std::views::adjacent_transform<3>(c, [](int a, int b, int d) { return a * 100 + b * 10 + d; });
    for (int x : at3) std::printf("%d ", x);
    std::printf("| ");
    // three-way max over a sliding window, and a 1-arg N=1 edge
    auto mx = std::views::adjacent_transform<2>(c, [](int x, int y) { return x > y ? x : y; });
    for (int x : mx) std::printf("%d ", x);
    std::printf("| ");
    auto s = std::views::adjacent_transform<2>(std::vector<std::string>{"a", "bb", "ccc"}, [](const std::string& x, const std::string& y) { return x + y; });
    for (const auto& x : s) std::printf("%s ", x.c_str());
    std::printf("\n");
    return 0;
}
