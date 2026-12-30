// P2387R3: range_adaptor_closure / bind_back
#include <ranges>
#include <functional>
#include <cstdio>
#include <vector>

struct add_n : std::ranges::range_adaptor_closure<add_n> {
    int n;
    constexpr explicit add_n(int x) : n(x) {}
    template <std::ranges::viewable_range R>
    constexpr auto operator()(R&& r) const {
        return std::views::transform(std::forward<R>(r), [n = n](int x) { return x + n; });
    }
};

int main() {
    std::vector<int> v{1, 2, 3};
    int a = 0;
    for (int x : v | add_n{5}) a += x;                       // 6+7+8 = 21
    auto both = add_n{2} | add_n{3};                         // closure | closure
    int b = 0;
    for (int x : std::views::iota(1, 4) | both) b += x;      // 6+7+8 = 21
    auto f = std::bind_back(std::plus<int>{}, 10);           // bind_back
    int c = 0;
    for (int x : std::views::iota(1, 4) | std::views::transform(f)) c += x;  // 11+12+13 = 36
    std::printf("a=%d b=%d c=%d f5=%d plus_noexcept=%d bindback_noexcept=%d\n",
                a, b, c, f(5),
                (int)noexcept(std::plus<int>{}(1, 2)),
                (int)noexcept(f(1)));
    return 0;
}
