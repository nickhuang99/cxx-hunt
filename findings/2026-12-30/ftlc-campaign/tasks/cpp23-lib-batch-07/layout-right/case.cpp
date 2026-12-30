// layout_right (P0009R18) — row-major mapping policy (default)
#include <mdspan>
#include <cstdio>
int main() {
    using E = std::extents<int, 2, 3>;
    std::layout_right::mapping<E> mr;
    std::printf("idx(1,2)=%d idx(1,0)=%d stride0=%d stride1=%d\n", (int)mr(1, 2), (int)mr(1, 0),
                (int)mr.stride(0), (int)mr.stride(1));
    std::printf("req=%d uniq=%d exh=%d strided=%d\n", (int)mr.required_span_size(),
                (int)mr.is_unique(), (int)mr.is_exhaustive(), (int)mr.is_strided());
    int data[6] = {1, 2, 3, 4, 5, 6};
    std::mdspan<int, E> m(data);                 // default layout = layout_right
    std::printf("same_layout=%d span(1,2)=%d\n",
                (int)std::is_same_v<std::mdspan<int, E>::layout_type, std::layout_right>, m[1, 2]);
    return 0;
}
