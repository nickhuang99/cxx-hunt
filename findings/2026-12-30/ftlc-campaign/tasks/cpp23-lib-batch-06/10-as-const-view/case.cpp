// P2278R4: views::as_const / as_const_view — view a range as const
#include <ranges>
#include <vector>
#include <string>
#include <type_traits>
#include <cstdio>
#include <utility>

int main() {
    std::vector<int> v{1, 2, 3};
    auto c = v | std::views::as_const;
    static_assert(std::is_same_v<std::ranges::range_reference_t<decltype(c)>, const int&>);
    static_assert(std::ranges::constant_range<decltype(c)>);
    static_assert(!std::ranges::constant_range<decltype(std::views::all(v))>);
    // already-const range is passed through
    const std::vector<int> cv{4, 5};
    auto c2 = cv | std::views::as_const;
    static_assert(std::is_same_v<std::ranges::range_reference_t<decltype(c2)>, const int&>);
    static_assert(std::ranges::constant_range<decltype(c2)>);
    // views::as_const on a set/map is identity (already const-referenced)
    std::vector<std::string> vs{"a"};
    auto c3 = std::views::as_const(vs);
    int sum = 0;
    for (int x : c) sum += x;
    std::string s;
    for (const auto& x : c3) s += x;
    // P2278R4 also allows as_const on a prvalue range? (as_const requires viewable-range)
    auto c4 = std::views::as_const(std::views::all(v));
    std::printf("sum=%d s=%s n=%zu\n", sum, s.c_str(), (size_t)std::ranges::distance(c4));
    return 0;
}
