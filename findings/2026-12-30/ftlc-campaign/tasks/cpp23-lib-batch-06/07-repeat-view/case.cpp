// P2474R2: views::repeat / repeat_view (bounded + unbounded, custom types)
#include <ranges>
#include <string>
#include <cstdio>
#include <concepts>

int main() {
    auto r = std::views::repeat(7, 3);
    static_assert(std::ranges::sized_range<decltype(r)>);
    static_assert(std::ranges::random_access_range<decltype(r)>);
    static_assert(std::ranges::common_range<decltype(r)>);
    std::printf("%zu ", r.size());
    for (int x : r) std::printf("%d", x);
    std::printf(" ");
    auto inf = std::views::repeat(9) | std::views::take(4);
    for (int x : inf) std::printf("%d", x);
    std::printf(" ");
    auto rs = std::views::repeat(std::string("ab"), 2);
    for (const auto& s : rs) std::printf("%s", s.c_str());
    std::printf(" ");
    // empty bound
    auto z = std::views::repeat(1, 0);
    std::printf("%zu %d %d\n", z.size(), (int)z.empty(), (int)(r[2] == 7));
    return 0;
}
