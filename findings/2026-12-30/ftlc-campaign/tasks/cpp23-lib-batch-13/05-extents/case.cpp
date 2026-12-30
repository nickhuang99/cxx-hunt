// feature: std::extents<IndexType, Extents...> (P0009R18, C++23)
// page: container/mdspan/extents (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/mdspan/extents.html)
// why: mdspan 的索引空间类型；混合 static extent（编译期）与 dynamic_extent（运行期），
//      提供 extent()/rank()/static_extent() 与 operator==。
// case: ① static + dynamic 混合 extents：static_assert rank / static_extent
//       ② extent(r) 运行期值 ③ operator== (同型 & 异型但等值) ④ 乘法算术：
//       extent 乘法溢出检查？用 size of mapping ⑤ 0-extent 边界（合法）
#include <mdspan>
#include <cstdio>
#include <type_traits>
#include <utility>

int main() {
    using E = std::extents<std::size_t, 2, std::dynamic_extent>;
    static_assert(E::rank() == 2);
    static_assert(E::static_extent(0) == 2);
    static_assert(E::static_extent(1) == std::dynamic_extent);
    static_assert(std::is_trivially_copyable_v<E>);

    const E e(5);                          // dynamic slot = 5
    bool v0 = e.extent(0) == 2 && e.extent(1) == 5;

    const std::extents<std::size_t, 2, std::dynamic_extent> e2(5);
    const std::extents<std::size_t, 2, 5> e3;   // 全静态同值
    bool eq_same = (e == e2);
    bool eq_diff = (e == e3);
    bool ne = (e != std::extents<std::size_t, 2, 6>{});

    // 0-extent 边界（合法 empty index space）
    const std::extents<std::size_t, 2, std::dynamic_extent> ez(0);
    bool z_ok = ez.extent(1) == 0;

    // 全 static 的 rank-3
    const std::extents<int, 1, 2, 3> e123;
    static_assert(decltype(e123)::rank() == 3);
    static_assert(decltype(e123)::static_extent(2) == 3);
    bool t_ok = e123.extent(0) == 1 && e123.extent(1) == 2 && e123.extent(2) == 3;

    std::printf("v0=%d eq_same=%d eq_diff=%d ne=%d z=%d t=%d\n",
                (int)v0, (int)eq_same, (int)eq_diff, (int)ne, (int)z_ok, (int)t_ok);
    return 0;
}
