// gamma_distribution (C++11 [rand.dist.pois.gamma])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(77);
    std::gamma_distribution<double> d(2.0, 2.0); // mean = alpha*beta = 4
    int nonneg = 1; double sum = 0;
    for (int i = 0; i < 4000; ++i) { double x = d(g); if (!(x >= 0.0)) nonneg = 0; sum += x; }
    double mean = sum / 4000.0;
    std::printf("nonneg=%d mean-band=%d\n", nonneg, mean > 3.4 && mean < 4.6);
    std::printf("params-ok=%d %d\n", d.alpha() == 2.0, d.beta() == 2.0);
    // alpha < 1 takes the boost branch
    std::gamma_distribution<double> small(0.5, 1.0);
    double s = 0; for (int i = 0; i < 1000; ++i) s += small(g);
    double m2 = s / 1000.0; // mean = 0.5
    std::printf("alpha-lt1-mean-band=%d\n", m2 > 0.3 && m2 < 0.7);
    std::printf("param-ok=%d\n", (d.param(std::gamma_distribution<double>::param_type(3.0, 1.5)), d.alpha() == 3.0 && d.beta() == 1.5));
    return 0;
}
