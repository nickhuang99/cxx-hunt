// feature: std::basic_common_reference<tuple-like> (P2165R4, C++23)
// page: utility/tuple/basic_common_reference (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/basic_common_reference.html)
// ISO: [tuple.ref] — basic_common_reference<TTuple, UTuple, TQual, UQual> 特化:
//      要求 TTuple 或 UTuple 是 std::tuple 特化、decay 后不变、元素数相同、
//      每个元素对可求 common_reference；type = std::tuple<...>。
// why: 让 tuple 与 tuple-like（array/pair）之间的 common_reference_with 概念可用，
//      从而 ranges 算法与代理引用能对 tuple-like 求公共引用类型。
// case: 典型用法（common_reference_t on tuple pairs；const 传播）
//       + 边界（array vs tuple 也可求公共引用；长度不等/无 common_reference 则无 type）
#include <tuple>
#include <array>
#include <utility>
#include <type_traits>
#include <cstdio>

template <class A, class B> concept has_cr = requires { typename std::common_reference_t<A, B>; };

int main() {
    // (1) 典型: tuple<int&> vs tuple<int&> -> tuple<int&>
    static_assert(std::is_same_v<std::common_reference_t<std::tuple<int&>, std::tuple<int&>>,
                                 std::tuple<int&>>);
    static_assert(std::common_reference_with<std::tuple<int&>, std::tuple<int&>>);

    // (2) 典型: const 传播 —— tuple<const int&> vs tuple<int&> -> tuple<const int&>
    static_assert(std::is_same_v<std::common_reference_t<std::tuple<const int&>, std::tuple<int&>>,
                                 std::tuple<const int&>>);

    // (3) 边界: array 与 tuple 也是 tuple-like（之一是 tuple 即可）
    static_assert(std::is_same_v<std::common_reference_t<std::array<int, 1>, std::tuple<int&>>,
                                 std::tuple<int>>);

    // (4) 边界: 相同类型 tuple<int>
    static_assert(std::is_same_v<std::common_reference_t<std::tuple<int>, std::tuple<int>>,
                                 std::tuple<int>>);

    // (5) 边界: 长度不等 (tuple<int> vs tuple<int,int>) → 无 common_reference
    static_assert(!has_cr<std::tuple<int>, std::tuple<int, int>>);

    std::printf("ok\n");
    return 0;
}
