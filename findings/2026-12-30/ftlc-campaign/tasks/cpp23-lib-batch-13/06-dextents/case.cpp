// feature: std::dextents<IndexType, Rank> = extents<IndexType, dynamic_extent × Rank> (C++23)
// page: container/mdspan/extents (local: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/container/mdspan/extents.html)
// why: 全动态 extents 的简写别名，避免写 N 个 std::dynamic_extent。
// case: ① dextents<size_t,3> == extents<size_t, d, d, d> ② 构造 / extent(r) ③ 用它做 mdspan 的 mapping
//       ④ 别名 rank/static_extent 静态断言 ⑤ 与 mdspan 2D/3D 构造 + 元素访问
#include <mdspan>
#include <cstdio>
#include <type_traits>

int main() {
    using D3 = std::dextents<std::size_t, 3>;
    static_assert(std::is_same_v<D3, std::extents<std::size_t, std::dynamic_extent,
                                                  std::dynamic_extent, std::dynamic_extent>>);
    static_assert(D3::rank() == 3);
    static_assert(D3::static_extent(0) == std::dynamic_extent);
    D3 d(2, 3, 4);
    bool ok = d.extent(0) == 2 && d.extent(1) == 3 && d.extent(2) == 4;
    bool eq = (d == D3(2, 3, 4));

    // mdspan with dextents mapping
    int buf[24];
    for (int i = 0; i < 24; ++i) buf[i] = i;
    std::mdspan<int, D3> m(buf, 2, 3, 4);
    bool m_ok = (m.rank() == 3) && (m.extent(2) == 4) && (m[1, 2, 3] == 23);

    // 别名模板简单性：dextents<IndexType, 0> 合法（rank-0）
    bool r0 = std::dextents<std::size_t, 0>::rank() == 0;

    std::printf("ok=%d eq=%d m_ok=%d r0=%d val=%d\n",
                (int)ok, (int)eq, (int)m_ok, (int)r0, m[1, 2, 3]);
    return 0;
}
