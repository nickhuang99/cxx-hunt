// P1032R1 — Misc constexpr bits
// (pointer_traits constexpr is P1006R1; constexpr unique_ptr is P2273R3 and constexpr
//  std::string / vector is P0784R7 — both C++23 / C++20-by-P0784 and NOT this paper)
// P1032R1 covers: constexpr swap/iterators for std::array, fill/fill_n, default_delete,
//   std::char_traits, std::allocator bits, std::error_code...
#include <algorithm>
#include <array>
#include <cstdio>
#include <memory>
#include <type_traits>

constexpr int sum_with_fill() {
    int a[5] = {};
    std::fill_n(a, 5, 3);
    return a[0] + a[4] + a[2];
}

constexpr int arr_swap_sum() {
    std::array<int, 3> a{1, 2, 3};
    std::array<int, 3> b{7, 8, 9};
    a.swap(b);
    return a[0] + a[1] + a[2];
}

constexpr int array_begin_end() {
    std::array<int, 3> a{4, 5, 6};
    return *a.begin() + *(a.end() - 1);   // constexpr begin()/end() (P1032R1)
}

int main() {
    static_assert(sum_with_fill() == 9);
    static_assert(arr_swap_sum() == 24);
    static_assert(array_begin_end() == 10);
    // default_delete: constexpr default ctor and constexpr operator() (P1032R1)
    static int* p = nullptr;
    constexpr std::default_delete<int> dd{};
    static_assert(std::is_trivially_default_constructible_v<std::default_delete<int>>);
    (void)dd; (void)p;
    // std::array constexpr comparison (P1032R1? operator== is P0415R1)
    std::printf("sum=%d swap=%d abe=%d\n",
                sum_with_fill(), arr_swap_sum(), array_begin_end());
    return 0;
}
