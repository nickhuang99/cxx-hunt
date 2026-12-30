// P1206R7: std::ranges::to<C>(range) — range conversion to container
#include <ranges>
#include <vector>
#include <list>
#include <string>
#include <cstdio>
int main() {
    auto v = std::views::iota(1, 5) | std::ranges::to<std::vector<int>>();
    auto l = std::ranges::to<std::list<int>>(std::views::iota(1, 4));
    std::vector<int> src{1, 2, 3};
    auto cp = src | std::ranges::to<std::vector<int>>();
    auto s = src | std::ranges::to<std::string>();
    auto nested = std::views::iota(0, 3)
                | std::views::transform([](int i) { return std::vector<int>(i, i); })
                | std::ranges::to<std::vector<std::vector<int>>>();
    auto sized = std::ranges::to<std::vector<int>>(std::views::iota(0, 6))
               | std::views::filter([](int x) { return x % 2; });
    std::printf("%zu %zu %zu %zu %zu %zu %d %d\n", v.size(), l.size(), cp.size(), s.size(),
                nested.size(), nested[2].size(), (int)(l.front() == 1), (int)cp[2]);
    (void)sized;
    return 0;
}
