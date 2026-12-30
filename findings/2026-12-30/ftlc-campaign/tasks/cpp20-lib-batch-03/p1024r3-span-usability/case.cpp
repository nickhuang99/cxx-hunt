// P1024R3 — Usability enhancements for std::span (C++20)
//   * no default ctor unless Extent == dynamic_extent ... (removed default ctor in C++20;
//     restored in C++26)
//   * std::span::subspan / first / last are constexpr/indexed (same as before)
//   * the 3-arg-ish ctor: span(It first, size_type count) was removed; span(It, End) kept
//     and made explicit/constrained
//   * constructors: span(&arr[0], 3), span(arr) (C++20 array-by-reference)
#include <array>
#include <cstdio>
#include <span>
#include <type_traits>
#include <vector>

int main() {
    int arr[5] = {1, 2, 3, 4, 5};
    // array by reference -> fixed extent (P1024R3 usability)
    std::span<int, 5> s = arr;
    static_assert(decltype(s)::extent == 5);

    // iterator + end
    std::span<int> s2(arr, arr + 5);
    // iterator + count (C++20 allowed; P1024R3 swapped the overloads to avoid ambiguity)
    std::span<int> s3(arr, 4);

    // subspan / first / last
    auto sub = s.first(2);
    auto sub2 = s.last(2);
    auto sub3 = s.subspan(1, 2);
    // P1024R3: constexpr-friendly compile-time subspan
    static constexpr int carr[4] = {10, 20, 30, 40};
    constexpr std::span<const int, 4> cs = carr;
    constexpr auto cf = cs.first(2);
    constexpr int cf0 = cf[0];
    static_assert(cf0 == 10);
    static_assert(cf.size() == 2);

    // span<const int> conversion from span<int> (non-const -> const)
    std::span<const int> sc = s2;

    std::printf("ext=%zu s2=%zu s3=%zu first=%d last=%d sub=%d,%d sc=%d\n",
                (size_t)decltype(s)::extent, s2.size(), s3.size(),
                sub[1], sub2[1], sub3[0], sub3[1], sc[4]);
    return 0;
}
