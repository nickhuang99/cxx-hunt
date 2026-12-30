// P0009R18 mdspan (+ P2599R2 operator[] with index/array, P2604R0 layout_stride)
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
    std::array<int, 8> a{10, 20, 30, 40, 50, 60, 70, 80};
    using map_t = std::layout_stride::mapping<std::dextents<std::size_t, 2>>;
    map_t mapping(std::dextents<std::size_t, 2>{2, 2}, std::array<std::size_t, 2>{3, 1});
    std::mdspan<int, std::dextents<std::size_t, 2>, std::layout_stride> s(a.data(), mapping);
    std::printf("sum=%d m12=%d rank=%zu ext=%zu,%zu opidx=%d stride=%d,%d\n",
                sum, m[1, 2], m.rank(), m.extent(0), m.extent(1),
                m[std::array<std::size_t, 2>{1, 0}], s[0, 1], s[1, 0]);
    return 0;
}
