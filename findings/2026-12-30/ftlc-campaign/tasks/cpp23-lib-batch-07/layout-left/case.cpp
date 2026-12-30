// layout_left (P0009R18) — column-major mapping policy
#include <mdspan>
#include <cstdio>
int main() {
    using E = std::extents<int, 2, 3>;
    std::layout_left::mapping<E> ml;
    std::printf("idx(1,2)=%d idx(0,1)=%d stride0=%d stride1=%d\n", (int)ml(1, 2), (int)ml(0, 1),
                (int)ml.stride(0), (int)ml.stride(1));
    std::printf("req=%d uniq=%d exh=%d strided=%d contiguous=%d\n", (int)ml.required_span_size(),
                (int)ml.is_unique(), (int)ml.is_exhaustive(), (int)ml.is_strided(),
                (int)ml.is_always_exhaustive());
    int data[6] = {1, 2, 3, 4, 5, 6};
    std::mdspan<int, E, std::layout_left> m(data);
    std::printf("span(1,2)=%d (%d)\n", m[1, 2], data[ml(1, 2)]);
    return 0;
}
