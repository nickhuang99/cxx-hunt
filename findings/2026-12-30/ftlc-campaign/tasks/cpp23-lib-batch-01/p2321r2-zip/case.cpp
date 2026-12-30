// P2321R2 views::zip, zip_transform, adjacent, adjacent_transform
#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main() {
    std::vector<int> a{1, 2, 3};
    std::vector<std::string> b{"a", "b", "c"};
    for (auto [x, y] : std::views::zip(a, b)) std::printf("%d%s ", x, y.c_str());
    std::printf("\n");
    for (auto t : std::views::zip_transform([](int x, const std::string& y) { return x + (int)y.size(); }, a, b))
        std::printf("%d ", t);
    std::printf("\n");
    for (auto [x, y] : std::views::adjacent<2>(a)) std::printf("%d%d ", x, y);
    std::printf("\n");
    for (auto t : std::views::adjacent_transform<2>(a, [](int x, int y) { return x * 10 + y; }))
        std::printf("%d ", t);
    std::printf("\n");
    std::vector<int> shortv{9};
    std::printf("zip_len=%d\n", (int)std::ranges::distance(std::views::zip(a, shortv)));
}
