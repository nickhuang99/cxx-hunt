// cauchy_distribution (C++11 [rand.dist.norm.cauchy]), cppreference numeric/random/cauchy_distribution
#include <random>
#include <cstdio>
#include <cmath>
#include <algorithm>
#include <vector>
int main() {
    std::mt19937 g(13);
    std::cauchy_distribution<double> d(0.0, 1.0);
    std::printf("params=%d %d\n", d.a() == 0.0, d.b() == 1.0);
    std::printf("minmax-inf=%d %d\n", std::isinf(d.min()), std::isinf(d.max()));
    // median of a standard Cauchy sample is near 0; heavy tails: no finite mean
    std::vector<double> v; v.reserve(20000);
    for (int i = 0; i < 20000; ++i) v.push_back(d(g));
    std::vector<double> w = v;
    std::sort(w.begin(), w.end());
    double med = w[w.size() / 2];
    std::printf("median-near-0=%d\n", std::fabs(med) < 0.06);
    // symmetry: ~half samples negative
    int neg = 0; for (size_t i = 0; i < v.size(); ++i) if (v[i] < 0) ++neg;
    std::printf("symmetric=%d\n", std::fabs(neg / 20000.0 - 0.5) < 0.03);
    // scale b > 0 widens: interquartile range of b=10 is 10x that of b=1
    std::cauchy_distribution<double> wide(0.0, 10.0);
    std::vector<double> wv; wv.reserve(20000);
    for (int i = 0; i < 20000; ++i) wv.push_back(wide(g));
    std::sort(wv.begin(), wv.end());
    double iqr1 = w[15000] - w[5000], iqr10 = wv[15000] - wv[5000];
    std::printf("scale-ok=%d\n", std::fabs(iqr10 / iqr1 - 10.0) < 3.0);
    std::cauchy_distribution<double> e(0.0, 1.0);
    std::printf("eq=%d\n", d == e);
    e.param(std::cauchy_distribution<double>::param_type(1.0, 2.0));
    std::printf("ne=%d %d %d\n", d != e, e.a() == 1.0, e.b() == 2.0);
    return 0;
}
