// lognormal_distribution (C++11 [rand.dist.norm.lognormal]), cppreference numeric/random/lognormal_distribution
#include <random>
#include <cstdio>
#include <cmath>
int main() {
    std::mt19937 g(7);
    std::lognormal_distribution<double> d(0.0, 0.5);
    std::printf("params=%d %d\n", d.m() == 0.0, d.s() == 0.5);
    std::printf("minmax=%d %d\n", d.min() == 0.0, std::isinf(d.max()) && d.max() > 0);
    int n = 20000, pos = 1; double s = 0;
    for (int i = 0; i < n; ++i) { double x = d(g); if (!(x > 0.0)) pos = 0; s += x; }
    double mean = s / n, expected = std::exp(0.0 + 0.25 / 2.0);
    std::printf("all-positive=%d\n", pos);
    std::printf("mean-ok=%d\n", std::fabs(mean - expected) < 0.08);
    // equality / inequality after param change
    std::lognormal_distribution<double> e(0.0, 0.5);
    std::printf("eq=%d\n", d == e);
    e.param(std::lognormal_distribution<double>::param_type(1.0, 0.25));
    std::printf("ne-after=%d params=%d %d\n", d != e, e.m() == 1.0, e.s() == 0.25);
    // boundary: zero scale -> constant e^m
    std::lognormal_distribution<double> z(1.0, 0.0);
    std::printf("zero-s=%d\n", std::fabs(z(g) - std::exp(1.0)) < 1e-12);
    return 0;
}
