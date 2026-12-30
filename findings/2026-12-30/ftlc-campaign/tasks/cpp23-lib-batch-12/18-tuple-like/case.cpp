// feature: tuple-like / pair-like (P2165R4, C++23) — exposition-only concept 的语义
// page: utility/tuple/tuple-like (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/tuple-like.html)
// ISO: [tuple.helper] / [tuple.like] — tuple-like 类型：array/pair/tuple/ranges::subrange
//      (+complex in C++26)；pair-like = tuple-like && tuple_size==2。
// why: C++23 的 tuple 协议扩展到所有 tuple-like（std::apply/tuple_cat/构造/比较接受
//      std::array/std::pair/std::ranges::subrange），使它们能互相构造与比较。
// case: 典型用法（tuple 从 array/pair 构造、tuple 比较 array、apply 到 array）
//       + 边界（std::tuple_size / std::get 对 array；subrange 的 tuple_size）
#include <tuple>
#include <array>
#include <utility>
#include <ranges>
#include <cstdio>
#include <string>

int main() {
    // (1) 典型: C++23 tuple 顺序构造函数接受 tuple-like（array）
    std::array<int, 2> arr{3, 4};
    std::tuple<int, int> t_from_arr(arr);

    // (2) 典型: tuple 与 array 比较（C++23 异构 tuple 比较）
    bool eq_array = (t_from_arr == arr);
    std::array<int, 2> arr2{3, 5};
    bool ne_array = (t_from_arr != arr2);

    // (3) 典型: std::apply 接受任何 tuple-like（array）
    int sum = std::apply([](int a, int b) { return a + b; }, arr);

    // (4) 边界: tuple_size/get 对 pair 与 array
    static_assert(std::tuple_size_v<std::array<int, 2>> == 2);
    static_assert(std::tuple_size_v<std::pair<int, double>> == 2);
    auto [p0, p1] = std::pair<int, int>{8, 9};
    bool structured = (p0 == 8 && p1 == 9);

    // (5) 边界: ranges::subrange 是 tuple-like（可 structured binding）
    int raw[3] = {1, 2, 3};
    std::ranges::subrange sr(raw, raw + 3);
    auto [b, e] = sr;
    bool subrange_ok = (e - b == 3);

    std::printf("t=%d,%d eq_arr=%d ne_arr=%d sum=%d structured=%d subrange=%d\n",
                std::get<0>(t_from_arr), std::get<1>(t_from_arr),
                (int)eq_array, (int)ne_array, sum, (int)structured, (int)subrange_ok);
    return 0;
}
