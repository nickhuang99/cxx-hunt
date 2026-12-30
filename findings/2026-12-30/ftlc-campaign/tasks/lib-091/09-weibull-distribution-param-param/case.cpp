#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::weibull_distribution<double> d(2.0, 1.5);
    std::weibull_distribution<double>::param_type p = d.param();
    std::weibull_distribution<double> d2(p);
    std::mt19937 g1(3), g2(3);
    bool same = true;
    for (int i = 0; i < 100; ++i) if (d(g1) != d2(g2)) same = false;
    d.param(p);
    std::printf("param_roundtrip=%d param_eq=%d\n", (int)same, (int)(p == d2.param()));
    return 0;
}
