// extreme_value_distribution (C++11 [rand.dist.pois.extreme])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(99);
    std::extreme_value_distribution<double> d(0.0, 1.0); // Gumbel mean = a + b*gamma ~ 0.5772
    double sum = 0; int finite = 1;
    for (int i = 0; i < 4000; ++i) { double x = d(g); if (x != x) finite = 0; sum += x; }
    double mean = sum / 4000.0;
    std::printf("finite=%d mean-band=%d\n", finite, mean > 0.48 && mean < 0.68);
    std::printf("params-ok=%d %d\n", d.a() == 0.0, d.b() == 1.0);
    // shifted/scaled: a=10, b=2 -> mean ~ 10 + 2*0.5772 = 11.15
    std::extreme_value_distribution<double> s(10.0, 2.0);
    double sum2 = 0; for (int i = 0; i < 2000; ++i) sum2 += s(g);
    double m2 = sum2 / 2000.0;
    std::printf("shifted-mean-band=%d\n", m2 > 10.7 && m2 < 11.6);
    std::printf("param-ok=%d\n", (d.param(std::extreme_value_distribution<double>::param_type(1.0, 2.0)), d.a() == 1.0 && d.b() == 2.0));
    return 0;
}
