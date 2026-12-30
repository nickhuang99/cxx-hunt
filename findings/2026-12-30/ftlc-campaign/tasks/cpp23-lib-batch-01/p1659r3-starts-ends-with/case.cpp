// P1659R3 ranges::starts_with() and ranges::ends_with()
#include <algorithm>
#include <ranges>
#include <string_view>
#include <string>
#include <cstdio>
int main() {
    std::string_view s = "hello world";
    std::string_view p = "hello";
    std::printf("%d %d %d %d\n", std::ranges::starts_with(s, p), std::ranges::ends_with(s, "world"),
                std::ranges::starts_with(s, "world"), std::ranges::ends_with(s, p));
    auto v = std::views::iota(1, 5);
    std::printf("%d %d\n", std::ranges::starts_with(v, std::views::iota(1, 3)),
                std::ranges::ends_with(v, std::views::iota(3, 5)));
    // empty needle
    std::printf("%d\n", std::ranges::starts_with(s, std::string_view{}));
}
