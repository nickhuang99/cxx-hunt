// fisher_f_distribution (C++11 [rand.dist.pois.extreme] / [rand.dist.pois.fisher_f]), cppreference numeric/random/fisher_f_distribution
#include <random>
#include <cstdio>
#include <cmath>
int main() {
    std::mt19937 g(17);
    std::fisher_f_distribution<double> d(10.0, 10.0);
    std::fisher_f_distribution<double> fresh(10.0, 10.0), fresh2(10.0, 10.0);
    std::printf("fresh-eq=%d fresh-ne=%d\n", fresh == fresh2, fresh != fresh2);
    std::printf("params=%d %d\n", d.m() == 10.0, d.n() == 10.0);
    std::printf("minmax=%d %d\n", d.min() == 0.0, std::isinf(d.max()));
    int n = 20000; double s = 0; int pos = 1;
    for (int i = 0; i < n; ++i) { double x = d(g); if (!(x > 0.0)) pos = 0; s += x; }
    // F(m,n) mean = n/(n-2) for n > 2 -> 10/8 = 1.25
    std::printf("positive=%d\n", pos);
    std::printf("mean-ok=%d\n", std::fabs(s / n - 1.25) < 0.15);
    // equality, param reset, reset keeps params
    std::fisher_f_distribution<double> e(10.0, 10.0);
    e.param(std::fisher_f_distribution<double>::param_type(3.0, 7.0));
    std::printf("param-ne=%d %d %d\n", fresh != e, e.m() == 3.0, e.n() == 7.0);
    d.reset();
    std::printf("reset-keeps=%d %d\n", d.m() == 10.0, d.n() == 10.0);
    return 0;
}
