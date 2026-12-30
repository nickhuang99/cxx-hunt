// P1227R2 — std::ssize() and unsigned extent for std::span (C++20)
#include <cstdio>
#include <iterator>
#include <ranges>
#include <span>
#include <type_traits>
#include <vector>
#include <array>

int main() {
    std::vector<int> v{1, 2, 3, 4};
    auto n1 = std::ssize(v);
    static_assert(std::is_same_v<decltype(n1), std::ptrdiff_t>);
    static_assert(std::is_same_v<decltype(n1), long>);

    std::array<int, 3> a{};
    std::span<int> s(a);
    auto n2 = std::ssize(s);
    // P1227R2: span's Extent is a size_t (unsigned) now; size() returns size_type = size_t
    static_assert(std::is_unsigned_v<decltype(std::span<int>::extent)>);
    static_assert(std::is_same_v<decltype(s.size()), std::size_t>);
    static_assert(std::span<int, 3>::extent == 3);
    static_assert(std::is_same_v<decltype(std::ssize(s)), std::ptrdiff_t>);
    // negative-subtracting comparison bug: s.size() - 1 vs ssize (signed)
    bool nonneg = std::ssize(s) >= 0;
    std::printf("n1=%ld n2=%ld size=%zu ext=%zu nonneg=%d\n",
                (long)n1, (long)n2, s.size(), (size_t)decltype(s)::extent, (int)nonneg);
    return 0;
}
