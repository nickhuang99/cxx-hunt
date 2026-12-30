// operator() (uniform_int_distribution) (C++11 [rand.dist.uint.eval]), cppreference numeric/random/uniform int distribution/operator()
#include <random>
#include <cstdio>
#include <set>
int main() {
    std::mt19937 g1(42), g2(42);
    std::uniform_int_distribution<int> d(1, 6);
    std::printf("minmax=%d %d\n", d.min() == 1, d.max() == 6);
    std::set<int> seen; int inrange = 1;
    for (int i = 0; i < 3000; ++i) { int x = d(g1); if (x < 1 || x > 6) inrange = 0; seen.insert(x); }
    std::printf("in-range=%d all-values=%d\n", inrange, seen.size() == 6);
    // deterministic given the same generator state
    int same = 1;
    {
        std::mt19937 ga(77), gb(77);
        std::uniform_int_distribution<int> e1(1, 6), e2(1, 6);
        for (int i = 0; i < 100; ++i) if (e1(ga) != e2(gb)) same = 0;
    }
    std::printf("deterministic=%d\n", same);
    // second overload: operator()(g, params) uses the given params WITHOUT changing d
    std::mt19937 g3(9);
    std::uniform_int_distribution<int>::param_type p(10, 20);
    int okp = 1; for (int i = 0; i < 500; ++i) { int x = d(g3, p); if (x < 10 || x > 20) okp = 0; }
    std::printf("param-overload=%d d-unchanged=%d %d\n", okp, d.a() == 1, d.b() == 6);
    // boundary: a == b is degenerate but valid, always returns a
    std::uniform_int_distribution<int> deg(7, 7);
    int alldeg = 1; for (int i = 0; i < 50; ++i) if (deg(g3) != 7) alldeg = 0;
    std::printf("degenerate=%d\n", alldeg);
    // full-range int distribution: negative values possible when a<0
    std::uniform_int_distribution<int> neg(-5, -1);
    int negok = 1; for (int i = 0; i < 300; ++i) { int x = neg(g3); if (x < -5 || x > -1) negok = 0; }
    std::printf("negative-range=%d\n", negok);
    return 0;
}
