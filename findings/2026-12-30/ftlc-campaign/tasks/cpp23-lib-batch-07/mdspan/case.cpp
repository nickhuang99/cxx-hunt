// mdspan (P0009R18 + P2599R2 operator[]) — non-owning multi-dimensional view
#include <mdspan>
#include <array>
#include <cstdio>
#include <cstddef>
int main() {
    int data[6] = {1, 2, 3, 4, 5, 6};
    std::mdspan<int, std::dextents<std::size_t, 2>> m(data, 2, 3);
    int sum = 0;
    for (std::size_t i = 0; i < m.extent(0); ++i)
        for (std::size_t j = 0; j < m.extent(1); ++j) sum += m[i, j];
    std::printf("sum=%d d12=%d rank=%zu ext=%zu,%zu size=%zu\n", sum, m[1, 2], m.rank(),
                m.extent(0), m.extent(1), m.size());
    std::array<std::size_t, 2> idx{1, 0};
    std::printf("arr_idx=%d static0=%zu dyn=%zu\n", m[idx],
                std::mdspan<int, std::extents<int, 2, 3>>(data).static_extent(0),
                std::dextents<std::size_t, 2>::rank_dynamic());
    std::printf("is_unique=%d is_strided=%d empty=%d\n", (int)m.is_unique(), (int)m.is_strided(),
                (int)m.empty());
    return 0;
}
