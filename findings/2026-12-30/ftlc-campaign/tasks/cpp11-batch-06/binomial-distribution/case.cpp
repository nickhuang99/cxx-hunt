// binomial_distribution (C++11 [rand.dist.bern.bin])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(22);
    std::binomial_distribution<int> d(20, 0.5);
    int bad = 0, sum = 0;
    for (int i = 0; i < 4000; ++i) { int x = d(g); if (x < 0 || x > 20) ++bad; sum += x; }
    double mean = sum / 4000.0;
    std::printf("range-bad=%d mean-band=%d\n", bad, mean > 8.5 && mean < 11.5);
    std::printf("t-ok=%d p-ok=%d\n", d.t() == 20, d.p() == 0.5);
    std::printf("minmax-ok=%d %d\n", d.min() == 0, d.max() == 20);
    // degenerate: t=1 is exactly bernoulli; t=1000 is a large mean
    std::binomial_distribution<int> one(1, 0.5);
    int s1 = 0; for (int i = 0; i < 1000; ++i) s1 += one(g);
    std::printf("t1-ok=%d\n", s1 >= 0 && s1 <= 1000);
    std::printf("param-ok=%d\n", (d.param(std::binomial_distribution<int>::param_type(10, 0.3)), d.t() == 10 && d.p() == 0.3));
    return 0;
}
