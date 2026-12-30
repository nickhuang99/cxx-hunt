// layout_stride (P2604R0) — general strided mapping policy
#include <mdspan>
#include <array>
#include <cstdio>
int main() {
    using E = std::extents<int, 2, 3>;
    std::layout_stride::mapping<E> ms(E{}, std::array<int, 2>{1, 2});   // column-ish strides
    std::printf("idx(1,2)=%d stride=%d,%d req=%d\n", (int)ms(1, 2), (int)ms.stride(0), (int)ms.stride(1),
                (int)ms.required_span_size());
    std::printf("uniq=%d exh=%d strided=%d always_exh=%d\n", (int)ms.is_unique(), (int)ms.is_exhaustive(),
                (int)ms.is_strided(), (int)ms.is_always_exhaustive());
    int data[8] = {10, 20, 30, 40, 50, 60, 70, 80};
    std::mdspan<int, E, std::layout_stride> m(data, ms);
    std::printf("span(1,1)=%d span(0,2)=%d\n", m[1, 1], m[0, 2]);
    return 0;
}
