// discrete_distribution (C++11 [rand.dist.samp.discrete]), cppreference numeric/random/discrete_distribution
#include <random>
#include <cstdio>
#include <cmath>
#include <vector>
int main() {
    std::mt19937 g(23);
    double w[] = {1.0, 2.0, 3.0};
    std::discrete_distribution<int> d(w, w + 3);
    std::vector<double> p = d.probabilities();
    bool pok = p.size() == 3 && std::fabs(p[0] - 1.0 / 6) < 1e-12 && std::fabs(p[1] - 2.0 / 6) < 1e-12
               && std::fabs(p[2] - 3.0 / 6) < 1e-12;
    std::printf("probabilities-ok=%d\n", pok);
    std::printf("minmax=%d %d\n", d.min() == 0, d.max() == 2);
    int cnt[3] = {0, 0, 0};
    for (int i = 0; i < 30000; ++i) { int k = d(g); if (k >= 0 && k < 3) cnt[k]++; }
    std::printf("freq-ok=%d\n", std::fabs(cnt[0] / 30000.0 - 1.0 / 6) < 0.02
                             && std::fabs(cnt[1] / 30000.0 - 2.0 / 6) < 0.02
                             && std::fabs(cnt[2] / 30000.0 - 3.0 / 6) < 0.02);
    // boundary: zero weight -> never selected
    double z[] = {0.0, 5.0, 0.0};
    std::discrete_distribution<int> dz(z, z + 3);
    int all1 = 1; for (int i = 0; i < 200; ++i) if (dz(g) != 1) all1 = 0;
    std::printf("zero-weight-only-middle=%d\n", all1);
    // boundary: default-constructed -> single outcome 0
    std::discrete_distribution<int> d0;
    std::printf("default=%d %d %d\n", d0.min() == 0, d0.max() == 0, d0(g) == 0);
    // equality + param reset
    std::discrete_distribution<int> e(w, w + 3);
    std::printf("eq=%d\n", d == e);
    double w2[] = {1.0, 1.0};
    e.param(std::discrete_distribution<int>::param_type(w2, w2 + 2));
    std::vector<double> p2 = e.probabilities();
    std::printf("param-reset=%d\n", e != d && p2.size() == 2 && std::fabs(p2[0] - 0.5) < 1e-12);
    // probabilities() must sum to 1
    double sum = 0; for (size_t i = 0; i < p.size(); ++i) sum += p[i];
    std::printf("sum1=%d\n", std::fabs(sum - 1.0) < 1e-12);
    return 0;
}
