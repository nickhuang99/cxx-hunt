// feature: std::common_type<tuple-like> (P2165R4, C++23)
// page: utility/tuple/common_type (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/tuple/common_type.html)
// ISO: [meta.trans.other] / [tuple.helper] — common_type<TTuple,UTuple> 特化：
//      要求之一为 std::tuple 特化、同长度、各元素对可求 common_type；
//      type = std::tuple<common_type_t<Ti,Ui>...>
// why: 让 tuple 与 array/pair 之间可求公共类型（ranges 的 common_type、属性算法）。
// case: 典型用法（tuple<int> vs tuple<long> → tuple<long>；tuple vs pair/array）
//       + 边界（长度不等 → 无 type；pair vs pair 走 pair 特化而非 tuple）
#include <tuple>
#include <array>
#include <utility>
#include <type_traits>
#include <cstdio>

template <class A, class B> concept has_ct = requires { typename std::common_type_t<A, B>; };

int main() {
    // (1) tuple<int> vs tuple<long> -> tuple<long>
    static_assert(std::is_same_v<std::common_type_t<std::tuple<int>, std::tuple<long>>,
                                 std::tuple<long>>);

    // (2) tuple<int,double> vs pair<long,float> -> tuple<long,double>
    static_assert(std::is_same_v<std::common_type_t<std::tuple<int, double>, std::pair<long, float>>,
                                 std::tuple<long, double>>);

    // (3) tuple<int,int> vs array<int,2> -> tuple<int,int>
    static_assert(std::is_same_v<std::common_type_t<std::tuple<int, int>, std::array<int, 2>>,
                                 std::tuple<int, int>>);

    // (4) 边界: pair vs pair —— 都有 pair 特化（[pair.helper]），结果是 pair
    static_assert(std::is_same_v<std::common_type_t<std::pair<int, int>, std::pair<long, long>>,
                                 std::pair<long, long>>);

    // (5) 边界: 长度不等 → 无 common_type
    static_assert(!has_ct<std::tuple<int>, std::tuple<int, int>>);

    std::printf("ok\n");
    return 0;
}
