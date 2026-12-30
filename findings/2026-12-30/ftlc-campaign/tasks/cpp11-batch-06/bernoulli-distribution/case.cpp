// bernoulli_distribution (C++11 [rand.dist.bern.bernoulli])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(1);
    std::bernoulli_distribution d(0.5);
    int t = 0, f = 0;
    for (int i = 0; i < 4000; ++i) { if (d(g)) ++t; else ++f; }
    std::printf("both-outcomes=%d\n", t > 0 && f > 0);
    std::printf("p-ok=%d\n", d.p() == 0.5);
    std::bernoulli_distribution p1(1.0);
    int alltrue = 1; for (int i = 0; i < 100; ++i) if (!p1(g)) alltrue = 0;
    std::printf("p1-always=%d\n", alltrue);
    std::bernoulli_distribution p0(0.0);
    int allfalse = 1; for (int i = 0; i < 100; ++i) if (p0(g)) allfalse = 0;
    std::printf("p0-never=%d\n", allfalse);
    std::printf("minmax-ok=%d %d\n", d.min() == 0, d.max() == 1);
    // param reset
    d.param(std::bernoulli_distribution::param_type(0.25));
    std::printf("param-ok=%d\n", d.p() == 0.25);
    return 0;
}
