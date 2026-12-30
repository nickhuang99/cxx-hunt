#include <algorithm>
#include <array>
#include <cstdio>
#include <iterator>
#include <vector>

struct P { int k; };

int main() {
    std::vector<int> v{1, 2, 3, 4, 5, 6};
    std::vector<int> ev, od;
    auto r = std::ranges::partition_copy(v, std::back_inserter(ev),
                                         std::back_inserter(od),
                                         [](int x) { return x % 2 == 0; });
    std::printf("n=%ld ev=", (long)(r.in - v.begin()));
    for (int x : ev) std::printf("%d,", x);
    std::printf(" od=");
    for (int x : od) std::printf("%d,", x);
    std::printf("\n");
    // projection feeds the predicate only; copied elements keep their type (P -> P)
    std::array<P, 4> a{{P{3}, P{4}, P{5}, P{8}}};
    std::array<P, 2> lt{}, ge{};
    auto r2 = std::ranges::partition_copy(a.begin(), a.end(), lt.begin(),
                                          ge.begin(), [](int x) { return x < 5; },
                                          &P::k);
    std::printf("proj lt=%d,%d ge=%d,%d o1=%ld o2=%ld\n", lt[0].k, lt[1].k, ge[0].k,
                ge[1].k, (long)(r2.out1 - lt.begin()), (long)(r2.out2 - ge.begin()));
    std::vector<int> e;
    int x = -1, y = -2;
    auto r3 = std::ranges::partition_copy(e, &x, &y, [](int) { return true; });
    std::printf("empty n=%ld x=%d y=%d\n", (long)(r3.in - e.begin()), x, y);
}
