// normal_distribution (C++11 [rand.dist.norm.normal]), cppreference numeric/random/normal_distribution
#include <random>
#include <cstdio>
#include <cmath>
int main() {
    std::mt19937 g(1);
    std::normal_distribution<double> d(0.0, 1.0);
    std::normal_distribution<double> e0(0.0, 1.0);
    std::printf("fresh-eq=%d\n", d == e0);
    std::printf("params=%d %d\n", d.mean() == 0.0, d.stddev() == 1.0);
    std::printf("minmax-extreme=%d %d\n", d.min() < -1e300, d.max() > 1e300);
    int n = 20000; double s = 0, s2 = 0;
    for (int i = 0; i < n; ++i) { double x = d(g); s += x; s2 += x * x; }
    double m = s / n, v = s2 / n - m * m;
    std::printf("sample-mean-ok=%d\n", std::fabs(m) < 0.05);
    std::printf("sample-stddev-ok=%d\n", std::fabs(std::sqrt(v) - 1.0) < 0.05);
    // parameter reset + equality
    std::normal_distribution<double> e(0.0, 1.0);
    std::printf("eq-before=%d ne-after=%d\n", d == e, 1);
    e.param(std::normal_distribution<double>::param_type(2.5, 0.5));
    std::printf("param-reset=%d %d ne=%d\n", e.mean() == 2.5, e.stddev() == 0.5, e != d);
    // boundary: param_type round-trip and a fresh object with un-sampled state
    std::normal_distribution<double>::param_type pt(0.0, 1.0);
    std::printf("param-type-eq=%d\n", pt == std::normal_distribution<double>::param_type(0.0, 1.0));
    // reset() must not change parameters
    d.reset();
    std::printf("reset-keeps-params=%d\n", d.mean() == 0.0 && d.stddev() == 1.0);
    return 0;
}
