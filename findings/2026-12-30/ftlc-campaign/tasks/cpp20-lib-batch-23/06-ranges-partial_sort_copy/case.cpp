#include <algorithm>
#include <cstdio>
#include <functional>
#include <vector>

int main() {
    std::vector<int> src{5, 1, 4, 2, 3};
    std::vector<int> out(3);
    auto r = std::ranges::partial_sort_copy(src, out);
    std::printf("o=");
    for (int x : out) std::printf("%d,", x);
    std::printf(" n=%ld in=%ld\n", (long)(r.out - out.begin()),
                (long)(r.in - src.begin()));
    std::vector<int> d(4, 0);
    std::ranges::partial_sort_copy(src, d, std::greater<>{});
    std::printf("desc=");
    for (int x : d) std::printf("%d,", x);
    std::printf("\n");
    std::vector<int> big(8, 0);
    auto r2 = std::ranges::partial_sort_copy(src, big);
    std::printf("big=");
    for (int i = 0; i < 8; ++i) std::printf("%d,", big[i]);
    std::printf(" n=%ld\n", (long)(r2.out - big.begin()));
    std::vector<int> src2{1, 2, 3};
    std::vector<int> small(2);
    std::ranges::partial_sort_copy(src2, small);
    std::printf("src5->out3asc? %d %d\n", small[0], small[1]);
    std::vector<int> e;
    auto r3 = std::ranges::partial_sort_copy(src, e);
    std::printf("emptyout=%ld\n", (long)(r3.out - e.begin()));
    std::vector<int> es;
    std::vector<int> o2{9, 9};
    auto r4 = std::ranges::partial_sort_copy(es, o2);
    std::printf("emptysrc=%ld o2=%d,%d\n", (long)(r4.out - o2.begin()), o2[0], o2[1]);
}
