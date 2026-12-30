// chi_squared_distribution (C++11 [rand.dist.pois.chi2]), cppreference numeric/random/chi_squared_distribution
#include <random>
#include <cstdio>
#include <cmath>
int main() {
    std::mt19937 g(11);
    std::chi_squared_distribution<double> d(2.0);
    std::printf("n-ok=%d\n", d.n() == 2.0);
    std::printf("minmax=%d %d\n", d.min() == 0.0, std::isinf(d.max()));
    int n = 20000; double s = 0, s2 = 0; int nonneg = 1;
    for (int i = 0; i < n; ++i) { double x = d(g); if (x < 0) nonneg = 0; s += x; s2 += x * x; }
    double m = s / n, v = s2 / n - m * m;
    // chi^2(2) == exp(mean 1/2): mean 2, variance 4
    std::printf("nonneg=%d\n", nonneg);
    std::printf("mean-ok=%d\n", std::fabs(m - 2.0) < 0.15);
    std::printf("var-ok=%d\n", std::fabs(v - 4.0) < 0.5);
    // boundary: n=1 (heaviest, positive density near 0) still positive
    std::chi_squared_distribution<double> one(1.0);
    int ok1 = 1; for (int i = 0; i < 100; ++i) if (!(one(g) > 0.0)) ok1 = 0;
    std::printf("n1-positive=%d\n", ok1);
    // param reset + equality
    std::chi_squared_distribution<double> e(2.0);
    std::printf("eq=%d\n", d == e);
    e.param(std::chi_squared_distribution<double>::param_type(5.0));
    std::printf("ne=%d n=%d\n", d != e, e.n() == 5.0);
    return 0;
}
