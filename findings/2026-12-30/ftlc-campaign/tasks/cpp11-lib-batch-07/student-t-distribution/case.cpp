// student_t_distribution (C++11 [rand.dist.norm.t]), cppreference numeric/random/student_t_distribution
#include <random>
#include <cstdio>
#include <cmath>
int main() {
    std::mt19937 g(19);
    std::student_t_distribution<double> d(10.0);
    std::printf("n-ok=%d\n", d.n() == 10.0);
    std::printf("minmax-inf=%d %d\n", std::isinf(d.min()), std::isinf(d.max()));
    int n = 20000; double s = 0, s2 = 0;
    for (int i = 0; i < n; ++i) { double x = d(g); s += x; s2 += x * x; }
    double m = s / n, v = s2 / n - m * m;
    // t(10): mean 0, variance n/(n-2) = 1.25
    std::printf("mean-ok=%d\n", std::fabs(m) < 0.06);
    std::printf("var-ok=%d\n", std::fabs(v - 1.25) < 0.15);
    // boundary: n = 1 -> Cauchy-like symmetric, median near 0
    std::student_t_distribution<double> c(1.0);
    int neg = 0; for (int i = 0; i < 4000; ++i) if (c(g) < 0) ++neg;
    std::printf("n1-symmetric=%d\n", std::fabs(neg / 4000.0 - 0.5) < 0.05);
    std::student_t_distribution<double> e(10.0);
    std::printf("eq=%d\n", d == e);
    e.param(std::student_t_distribution<double>::param_type(4.0));
    std::printf("ne=%d n=%d\n", d != e, e.n() == 4.0);
    return 0;
}
