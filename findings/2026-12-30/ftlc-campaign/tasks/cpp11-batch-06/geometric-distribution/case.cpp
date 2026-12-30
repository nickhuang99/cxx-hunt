// geometric_distribution (C++11 [rand.dist.bern.geo])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(44);
    std::geometric_distribution<int> d(0.25);
    int nonneg = 1; long sum = 0;
    for (int i = 0; i < 4000; ++i) { int x = d(g); if (x < 0) nonneg = 0; sum += x; }
    double mean = sum / 4000.0; // expected (1-p)/p = 3
    std::printf("nonneg=%d mean-band=%d\n", nonneg, mean > 2.0 && mean < 4.0);
    std::printf("p-ok=%d\n", d.p() == 0.25);
    std::printf("minmax-ok=%d %d\n", d.min() == 0, d.max() == 2147483647);
    std::geometric_distribution<int> near(0.999999);
    int s0 = 0; for (int i = 0; i < 200; ++i) if (near(g) == 0) ++s0;
    std::printf("p-near1-mostly0=%d\n", s0 > 100);
    std::printf("param-ok=%d\n", (d.param(std::geometric_distribution<int>::param_type(0.5)), d.p() == 0.5));
    return 0;
}
