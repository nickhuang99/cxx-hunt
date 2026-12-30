// negative_binomial_distribution (C++11 [rand.dist.bern.negbin])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(33);
    std::negative_binomial_distribution<int> d(5, 0.5);
    int nonneg = 1; long sum = 0;
    for (int i = 0; i < 4000; ++i) { int x = d(g); if (x < 0) nonneg = 0; sum += x; }
    double mean = sum / 4000.0; // expected k(1-p)/p = 5
    std::printf("nonneg=%d mean-band=%d\n", nonneg, mean > 3.5 && mean < 6.5);
    std::printf("k-p-ok=%d %d\n", d.k() == 5, d.p() == 0.5);
    std::printf("minmax-ok=%d %d\n", d.min() == 0, d.max() == 2147483647);
    // k=1 is the geometric distribution
    std::negative_binomial_distribution<int> geo(1, 0.5);
    std::printf("k1-range-ok=%d\n", geo(g) >= 0);
    std::printf("param-ok=%d\n", (d.param(std::negative_binomial_distribution<int>::param_type(3, 0.25)), d.k() == 3 && d.p() == 0.25));
    return 0;
}
