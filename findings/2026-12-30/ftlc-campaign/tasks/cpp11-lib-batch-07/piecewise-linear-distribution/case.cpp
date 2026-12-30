// piecewise_linear_distribution (C++11 [rand.dist.samp.plinear]), cppreference numeric/random/piecewise_linear_distribution
#include <random>
#include <cstdio>
#include <cmath>
#include <vector>
int main() {
    std::mt19937 g(31);
    double b[] = {0.0, 1.0, 2.0};
    double w[] = {0.0, 1.0, 0.0};   // triangular density on [0,2), peak at 1
    std::piecewise_linear_distribution<double> d(b, b + 3, w);
    std::vector<double> dns = d.densities();
    std::printf("densities-ok=%d\n", dns.size() == 3 && std::fabs(dns[0]) < 1e-12
                                    && std::fabs(dns[1] - 1.0) < 1e-12 && std::fabs(dns[2]) < 1e-12);
    std::printf("minmax=%d %d\n", d.min() == 0.0, d.max() == 2.0);
    std::vector<double> iv = d.intervals();
    double p0 = 0.5 * (dns[0] + dns[1]) * (iv[1] - iv[0]);
    double p1 = 0.5 * (dns[1] + dns[2]) * (iv[2] - iv[1]);
    std::printf("prob-half=%d\n", iv.size() == 3 && std::fabs(p0 - 0.5) < 1e-12 && std::fabs(p1 - 0.5) < 1e-12);
    int low = 0, mid = 0, out = 0;
    for (int i = 0; i < 20000; ++i) {
        double x = d(g);
        if (x < 0.0 || x >= 2.0) out++;
        else if (std::fabs(x - 1.0) < 0.25) mid++;
        else if (x < 0.25 || x > 1.75) low++;
    }
    // triangle: P(|x-1|<0.25) = 1 - 0.5*(0.75)^2*2 = 0.4375 ; P(x<0.25 or x>1.75) = 2*(0.5*0.25*0.25) = 0.0625
    std::printf("in-range=%d peak-ok=%d edge-ok=%d\n", out == 0, std::fabs(mid / 20000.0 - 0.4375) < 0.03,
                std::fabs(low / 20000.0 - 0.0625) < 0.02);
    // boundary: constant weights -> uniform density 0.5 each interval
    double cw[] = {1.0, 1.0, 1.0};
    std::piecewise_linear_distribution<double> u(b, b + 3, cw);
    std::vector<double> ud = u.densities();
    std::printf("constant-density=%d\n", std::fabs(ud[0] - 0.5) < 1e-12 && std::fabs(ud[1] - 0.5) < 1e-12);
    std::piecewise_linear_distribution<double> e(b, b + 3, w);
    std::printf("eq=%d\n", d == e);
    return 0;
}
