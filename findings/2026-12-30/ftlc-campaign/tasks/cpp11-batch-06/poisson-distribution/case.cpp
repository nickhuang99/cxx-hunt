// poisson_distribution (C++11 [rand.dist.pois.poisson])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(55);
    std::poisson_distribution<int> d(4.0);
    int nonneg = 1; long sum = 0;
    for (int i = 0; i < 4000; ++i) { int x = d(g); if (x < 0) nonneg = 0; sum += x; }
    double mean = sum / 4000.0;
    std::printf("nonneg=%d mean-band=%d\n", nonneg, mean > 3.3 && mean < 4.7);
    std::printf("mean-ok=%d\n", d.mean() == 4.0);
    std::printf("minmax-ok=%d %d\n", d.min() == 0, d.max() == 2147483647);
    // large mean uses the normal-approximation path
    std::poisson_distribution<int> big(1000.0);
    int x = big(g);
    std::printf("large-mean-plausible=%d\n", x > 800 && x < 1200);
    // zero mean: a Poisson(0) variate is always 0 in practice (implementation-defined for illegal param, skip)
    std::printf("param-ok=%d\n", (d.param(std::poisson_distribution<int>::param_type(2.5)), d.mean() == 2.5));
    return 0;
}
