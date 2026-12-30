// weibull_distribution (C++11 [rand.dist.pois.weibull])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(88);
    std::weibull_distribution<double> d(2.0, 1.0); // Weibull mean = b*Gamma(1+1/a)
    int nonneg = 1; double sum = 0;
    for (int i = 0; i < 4000; ++i) { double x = d(g); if (!(x >= 0.0)) nonneg = 0; sum += x; }
    double mean = sum / 4000.0; // a=2,b=1 => mean = Gamma(1.5) = 0.8862
    std::printf("nonneg=%d mean-band=%d\n", nonneg, mean > 0.80 && mean < 0.97);
    std::printf("params-ok=%d %d\n", d.a() == 2.0, d.b() == 1.0);
    std::printf("minmax-ok=%d\n", d.min() == 0.0);
    std::printf("param-ok=%d\n", (d.param(std::weibull_distribution<double>::param_type(1.0, 2.0)), d.a() == 1.0 && d.b() == 2.0));
    return 0;
}
