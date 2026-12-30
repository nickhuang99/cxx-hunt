// piecewise_constant_distribution (C++11 [rand.dist.samp.pconst]), cppreference numeric/random/piecewise_constant_distribution
#include <random>
#include <cstdio>
#include <cmath>
#include <vector>
int main() {
    std::mt19937 g(29);
    double b[] = {0.0, 1.0, 2.0};
    double w[] = {1.0, 1.0};
    std::piecewise_constant_distribution<double> d(b, b + 3, w);
    std::vector<double> dns = d.densities();
    std::printf("densities-ok=%d\n", dns.size() == 2 && std::fabs(dns[0] - 0.5) < 1e-12
                                    && std::fabs(dns[1] - 0.5) < 1e-12);
    std::vector<double> iv = d.intervals();
    std::printf("intervals-ok=%d\n", iv.size() == 3 && iv[0] == 0.0 && iv[1] == 1.0 && iv[2] == 2.0);
    std::printf("minmax=%d %d\n", d.min() == 0.0, d.max() == 2.0);
    int lo = 0, hi = 0, out = 0;
    for (int i = 0; i < 20000; ++i) { double x = d(g); if (x < 0.0 || x >= 2.0) out++; else if (x < 1.0) lo++; else hi++; }
    std::printf("in-range=%d half-ok=%d\n", out == 0, std::fabs(lo / 20000.0 - 0.5) < 0.03);
    // boundary: second weight 0 -> everything in the first interval
    double w2[] = {1.0, 0.0};
    std::piecewise_constant_distribution<double> z(b, b + 3, w2);
    int alllo = 1; for (int i = 0; i < 200; ++i) { double x = z(g); if (!(x >= 0.0 && x < 1.0)) alllo = 0; }
    std::printf("zero-weight-interval=%d\n", alllo);
    // per-interval probability = density * width must sum to 1
    double sum = 0; for (size_t i = 0; i < dns.size(); ++i) sum += dns[i] * (iv[i + 1] - iv[i]);
    std::printf("prob-sum1=%d\n", std::fabs(sum - 1.0) < 1e-12);
    std::piecewise_constant_distribution<double> e(b, b + 3, w);
    std::printf("eq=%d\n", d == e);
    return 0;
}
