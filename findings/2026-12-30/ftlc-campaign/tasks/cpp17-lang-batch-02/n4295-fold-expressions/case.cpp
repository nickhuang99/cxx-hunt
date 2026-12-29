// N4295: Fold Expressions (C++17)
#include <cstdio>
#include <utility>

template <class... T> auto sum_r(T... t) { return (t + ...); }        // unary right fold
template <class... T> auto sum_b(T... t) { return (0 + ... + t); }    // binary left fold, empty=0
template <class... T> auto sub_r(T... t) { return (t - ... - 0); }    // right: 1-(2-(3-0))
template <class... T> auto sub_l(T... t) { return (0 - ... - t); }    // left: ((0-1)-2)-3
template <class... T> bool all(T... t) { return (t && ...); }         // empty => true
template <class... T> bool any(T... t) { return (t || ...); }         // empty => false
template <class... T> void comma(T... t) { ((std::printf("%d ", t)), ...); }
template <class... T> int count_bytes(T... t) { return (0 + ... + (int)sizeof(T)); }

int main() {
    std::printf("sum_r=%d sum_b=%d empty_b=%d\n", sum_r(1, 2, 3), sum_b(4, 5), sum_b());
    std::printf("sub_r=%d sub_l=%d\n", sub_r(1, 2, 3), sub_l(1, 2, 3));
    std::printf("all=%d all_empty=%d any=%d any_empty=%d\n", all(true, true), all(), any(false, true), any());
    comma(1, 2, 3);
    std::printf("\nbytes=%d\n", count_bytes(1, 2.0, 'c', 3L));
    return 0;
}
