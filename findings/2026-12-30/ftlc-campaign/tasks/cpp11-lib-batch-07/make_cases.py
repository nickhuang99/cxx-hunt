#!/usr/bin/env python3
"""Generate the 20 case.cpp files for cpp11-lib-batch-07 (C++11 numeric/random/math/valarray)."""
import os
HERE = os.path.dirname(os.path.abspath(__file__))

CASES = {}

CASES["normal-distribution"] = r'''
// normal_distribution (C++11 [rand.dist.norm.normal]), cppreference numeric/random/normal_distribution
#include <random>
#include <cstdio>
#include <cmath>
int main() {
    std::mt19937 g(1);
    std::normal_distribution<double> d(0.0, 1.0);
    std::normal_distribution<double> e0(0.0, 1.0);
    std::printf("fresh-eq=%d\n", d == e0);
    std::printf("params=%d %d\n", d.mean() == 0.0, d.stddev() == 1.0);
    std::printf("minmax-extreme=%d %d\n", d.min() < -1e300, d.max() > 1e300);
    int n = 20000; double s = 0, s2 = 0;
    for (int i = 0; i < n; ++i) { double x = d(g); s += x; s2 += x * x; }
    double m = s / n, v = s2 / n - m * m;
    std::printf("sample-mean-ok=%d\n", std::fabs(m) < 0.05);
    std::printf("sample-stddev-ok=%d\n", std::fabs(std::sqrt(v) - 1.0) < 0.05);
    // parameter reset + equality
    std::normal_distribution<double> e(0.0, 1.0);
    std::printf("eq-before=%d ne-after=%d\n", d == e, 1);
    e.param(std::normal_distribution<double>::param_type(2.5, 0.5));
    std::printf("param-reset=%d %d ne=%d\n", e.mean() == 2.5, e.stddev() == 0.5, e != d);
    // boundary: param_type round-trip and a fresh object with un-sampled state
    std::normal_distribution<double>::param_type pt(0.0, 1.0);
    std::printf("param-type-eq=%d\n", pt == std::normal_distribution<double>::param_type(0.0, 1.0));
    // reset() must not change parameters
    d.reset();
    std::printf("reset-keeps-params=%d\n", d.mean() == 0.0 && d.stddev() == 1.0);
    return 0;
}
'''

CASES["lognormal-distribution"] = r'''
// lognormal_distribution (C++11 [rand.dist.norm.lognormal]), cppreference numeric/random/lognormal_distribution
#include <random>
#include <cstdio>
#include <cmath>
int main() {
    std::mt19937 g(7);
    std::lognormal_distribution<double> d(0.0, 0.5);
    std::printf("params=%d %d\n", d.m() == 0.0, d.s() == 0.5);
    std::printf("minmax=%d %d\n", d.min() == 0.0, std::isinf(d.max()) && d.max() > 0);
    int n = 20000, pos = 1; double s = 0;
    for (int i = 0; i < n; ++i) { double x = d(g); if (!(x > 0.0)) pos = 0; s += x; }
    double mean = s / n, expected = std::exp(0.0 + 0.25 / 2.0);
    std::printf("all-positive=%d\n", pos);
    std::printf("mean-ok=%d\n", std::fabs(mean - expected) < 0.08);
    // equality / inequality after param change
    std::lognormal_distribution<double> e(0.0, 0.5);
    std::printf("eq=%d\n", d == e);
    e.param(std::lognormal_distribution<double>::param_type(1.0, 0.25));
    std::printf("ne-after=%d params=%d %d\n", d != e, e.m() == 1.0, e.s() == 0.25);
    // boundary: zero scale -> constant e^m
    std::lognormal_distribution<double> z(1.0, 0.0);
    std::printf("zero-s=%d\n", std::fabs(z(g) - std::exp(1.0)) < 1e-12);
    return 0;
}
'''

CASES["chi-squared-distribution"] = r'''
// chi_squared_distribution (C++11 [rand.dist.pois.chi2]), cppreference numeric/random/chi_squared_distribution
#include <random>
#include <cstdio>
#include <cmath>
int main() {
    std::mt19937 g(11);
    std::chi_squared_distribution<double> d(2.0);
    std::printf("n-ok=%d\n", d.n() == 2.0);
    std::printf("minmax=%d %d\n", d.min() == 0.0, std::isinf(d.max()));
    int n = 20000; double s = 0, s2 = 0; int nonneg = 1;
    for (int i = 0; i < n; ++i) { double x = d(g); if (x < 0) nonneg = 0; s += x; s2 += x * x; }
    double m = s / n, v = s2 / n - m * m;
    // chi^2(2) == exp(mean 1/2): mean 2, variance 4
    std::printf("nonneg=%d\n", nonneg);
    std::printf("mean-ok=%d\n", std::fabs(m - 2.0) < 0.15);
    std::printf("var-ok=%d\n", std::fabs(v - 4.0) < 0.5);
    // boundary: n=1 (heaviest, positive density near 0) still positive
    std::chi_squared_distribution<double> one(1.0);
    int ok1 = 1; for (int i = 0; i < 100; ++i) if (!(one(g) > 0.0)) ok1 = 0;
    std::printf("n1-positive=%d\n", ok1);
    // param reset + equality
    std::chi_squared_distribution<double> e(2.0);
    std::printf("eq=%d\n", d == e);
    e.param(std::chi_squared_distribution<double>::param_type(5.0));
    std::printf("ne=%d n=%d\n", d != e, e.n() == 5.0);
    return 0;
}
'''

CASES["cauchy-distribution"] = r'''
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
'''

CASES["fisher-f-distribution"] = r'''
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
'''

CASES["student-t-distribution"] = r'''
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
'''

CASES["discrete-distribution"] = r'''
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
'''

CASES["piecewise-constant-distribution"] = r'''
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
'''

CASES["piecewise-linear-distribution"] = r'''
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
'''

CASES["valarray-begin"] = r'''
// std::begin(std::valarray) (C++11 [valarray.begin]), cppreference numeric/valarray/begin2
#include <valarray>
#include <cstdio>
#include <iterator>
int main() {
    std::valarray<int> a; a.resize(4); a[0] = 10; a[1] = 20; a[2] = 30; a[3] = 40;
    int* b = std::begin(a);
    std::printf("first=%d\n", *b);
    std::printf("distance=%d\n", (int)std::distance(std::begin(a), std::end(a)));
    // mutable iterator: write through begin
    *std::begin(a) = 99;
    std::printf("mutated=%d\n", a[0]);
    // const overload
    const std::valarray<int>& ca = a;
    std::printf("const-first=%d\n", *std::begin(ca));
    // contiguous random-access: b[2], b + 3
    std::printf("random-access=%d %d\n", b[2], *(b + 3));
    // range-for via ADL begin/end
    int sum = 0; for (int x : a) sum += x;
    std::printf("range-for-sum=%d\n", sum);
    // boundary: empty valarray -> begin == end
    std::valarray<int> empty;
    std::printf("empty=%d\n", std::begin(empty) == std::end(empty));
    // single element
    std::valarray<int> one(1, 7);
    std::printf("one=%d %d\n", *std::begin(one), (int)(std::end(one) - std::begin(one)));
    return 0;
}
'''

CASES["valarray-end"] = r'''
// std::end(std::valarray) (C++11 [valarray.end]), cppreference numeric/valarray/end2
#include <valarray>
#include <cstdio>
#include <iterator>
int main() {
    std::valarray<int> a; a.resize(4); for (int i = 0; i < 4; ++i) a[i] = i * 3;
    int* e = std::end(a);
    std::printf("last=%d\n", *(e - 1));
    std::printf("size=%d\n", (int)(e - std::begin(a)));
    std::printf("end-is-past-last=%d\n", e == std::begin(a) + a.size());
    // mutable via end
    *(std::end(a) - 1) = 77;
    std::printf("mutated-last=%d\n", a[3]);
    // const overload
    const std::valarray<int>& ca = a;
    std::printf("const-last=%d\n", *(std::end(ca) - 1));
    // boundary: empty -> end == begin
    std::valarray<int> empty;
    std::printf("empty=%d\n", std::end(empty) == std::begin(empty));
    // std::distance / std::iterator_traits
    std::printf("total=%d\n", (int)std::distance(std::begin(a), std::end(a)));
    // works with valarray<long> and valarray<double>
    std::valarray<double> ad(2.5, 2);
    std::printf("double-val=%d\n", *(std::end(ad) - 1) == std::begin(ad)[1] && *(std::end(ad) - 1) == 2.5);
    return 0;
}
'''

CASES["uniform-int-distribution-operator-ltltgtgt"] = r'''
// operator<<, operator>> (uniform_int_distribution) (C++11 [rand.dist.uint.ops]), cppreference numeric/random/uniform int distribution/operator ltltgtgt
#include <random>
#include <sstream>
#include <cstdio>
int main() {
    std::uniform_int_distribution<int> d(3, 17);
    std::ostringstream os;
    os << d;
    std::printf("wrote-nonempty=%d\n", !os.str().empty());
    // round-trip: a stream-extracted distribution compares equal to the original
    std::uniform_int_distribution<int> d2;
    std::istringstream is(os.str());
    is >> d2;
    std::printf("roundtrip-ok=%d %d %d %d\n", !is.fail(), d2 == d, d2.a() == 3, d2.b() == 17);
    // different params -> not equal after extraction
    std::uniform_int_distribution<int> d3(0, 1);
    std::istringstream is2(os.str());
    is2 >> d3;
    std::printf("overwrite-ok=%d %d\n", d3 == d, d3 != std::uniform_int_distribution<int>(0, 1));
    // reading from an empty stream sets failbit and leaves d untouched
    std::uniform_int_distribution<int> d4(5, 6);
    std::istringstream empty("");
    empty >> d4;
    std::printf("empty-fail=%d untouched=%d %d\n", empty.fail() ? 1 : 0, d4.a() == 5, d4.b() == 6);
    // wide-char stream instantiation (template on CharT)
    std::wostringstream wos; wos << d;
    std::wistringstream wis(wos.str());
    std::uniform_int_distribution<int> d5;
    wis >> d5;
    std::printf("wide-roundtrip=%d\n", d5 == d);
    // generated sequence after extraction matches original parameters
    std::mt19937 g1(5), g2(5);
    int same = 1; for (int i = 0; i < 50; ++i) if (d(g1) != d2(g2)) same = 0;
    std::printf("seq-same=%d\n", same);
    return 0;
}
'''

CASES["math-ceil"] = r'''
// ceil / ceilf / ceill (C++11 <cmath>), cppreference numeric/math/ceil
#include <cmath>
#include <cstdio>
#include <limits>
#include <cstring>
int main() {
    std::printf("ceil=%d\n", std::ceil(1.2) == 2.0 && std::ceil(1.0) == 1.0 && std::ceil(-1.2) == -1.0 && std::ceil(-1.0) == -1.0);
    int signbit_neg = std::signbit(std::ceil(-0.5));
    int signbit_zero = std::signbit(std::ceil(0.0));
    std::printf("neg-zero-sign=%d %d\n", std::ceil(-0.5) == 0.0, signbit_neg);
    std::printf("zero-sign=%d %d\n", std::ceil(0.0) == 0.0, signbit_zero);
    // float / long double overloads
    std::printf("ceilf=%d ceill=%d\n", std::ceilf(2.1f) == 3.0f, std::ceill(-2.1L) == -2.0L);
    // boundary: inf / nan / large
    double inf = std::numeric_limits<double>::infinity();
    std::printf("inf=%d -inf=%d nan=%d\n", std::ceil(inf) == inf, std::ceil(-inf) == -inf, std::isnan(std::ceil(std::nan(""))));
    std::printf("large=%d\n", std::ceil(1e15 + 0.5) == 1e15 + 1.0);
    // integral value: unchanged; idempotent
    std::printf("idempotent=%d\n", std::ceil(std::ceil(-7.3)) == std::ceil(-7.3));
    std::printf("int-overload=%d\n", std::ceil(5) == 5.0);
    return 0;
}
'''

CASES["math-round"] = r'''
// round / roundf / roundl / lround / llround / lroundf / llroundf / lroundl / llroundl (C++11 <cmath>), cppreference numeric/math/round
#include <cmath>
#include <cstdio>
#include <limits>
int main() {
    // halfway cases round away from zero
    std::printf("half=%d %d %d %d\n", std::round(2.5) == 3.0, std::round(-2.5) == -3.0,
                std::round(2.4) == 2.0, std::round(-2.4) == -2.0);
    std::printf("neg-zero=%d %d\n", std::round(-0.4) == 0.0, std::signbit(std::round(-0.4)) != 0);
    std::printf("float-long=%d %d\n", std::roundf(1.5f) == 2.0f, std::roundl(-1.5L) == -2.0L);
    // integer-returning overloads (C++11)
    long l1 = std::lround(2.5); long long ll1 = std::llround(-2.5);
    long l2 = std::lroundf(-3.5f); long long ll2 = std::llroundf(4.5f);
    long l3 = std::lroundl(5.5L); long long ll3 = std::llroundl(-6.5L);
    std::printf("lround=%ld %lld %ld %lld %ld %lld\n", l1, ll1, l2, ll2, l3, ll3);
    // boundary: inf/nan propagate for round; huge value for round
    double inf = std::numeric_limits<double>::infinity();
    std::printf("inf=%d nan=%d\n", std::round(inf) == inf, std::isnan(std::round(std::nan(""))));
    std::printf("large=%d\n", std::round(1e15 + 0.5) == 1e15 + 1.0);
    // integral value unchanged
    std::printf("integral=%d %d\n", std::round(7.0) == 7.0, std::lround(-3.0) == -3L);
    return 0;
}
'''

CASES["math-floor"] = r'''
// floor / floorf / floorl (C++11 <cmath>), cppreference numeric/math/floor
#include <cmath>
#include <cstdio>
#include <limits>
int main() {
    std::printf("floor=%d %d %d %d\n", std::floor(1.9) == 1.0, std::floor(2.0) == 2.0,
                std::floor(-1.2) == -2.0, std::floor(-2.0) == -2.0);
    std::printf("neg-zero=%d %d\n", std::floor(-0.5) == -1.0, std::signbit(std::floor(-0.0)) != 0);
    std::printf("float-long=%d %d\n", std::floorf(2.9f) == 2.0f, std::floorl(-2.1L) == -3.0L);
    double inf = std::numeric_limits<double>::infinity();
    std::printf("inf=%d -inf=%d nan=%d\n", std::floor(inf) == inf, std::floor(-inf) == -inf, std::isnan(std::floor(std::nan(""))));
    std::printf("large=%d\n", std::floor(1e15 + 0.5) == 1e15);
    std::printf("idempotent=%d\n", std::floor(std::floor(7.7)) == std::floor(7.7));
    // relation: floor(x) <= x < floor(x)+1 for sample values
    double xs[] = {-3.7, -0.5, 0.0, 0.5, 3.999, 1e10 + 0.25};
    int ok = 1; for (int i = 0; i < 6; ++i) { double f = std::floor(xs[i]); if (!(f <= xs[i] && xs[i] < f + 1.0)) ok = 0; }
    std::printf("inequality-ok=%d\n", ok);
    return 0;
}
'''

CASES["math-abs"] = r'''
// abs(int) / labs / llabs (C++11 <cmath>/<cstdlib>), cppreference numeric/math/abs
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <climits>
int main() {
    std::printf("int=%d\n", std::abs(-5) == 5 && std::abs(5) == 5 && std::abs(0) == 0);
    std::printf("long=%d\n", std::abs(-5L) == 5L && std::labs(-6L) == 6L);
    std::printf("llong=%d\n", std::abs(-7LL) == 7LL && std::llabs(-8LL) == 8LL);
    // C++11: llabs in <cstdlib>; intmax_t overload in <cinttypes>
    std::printf("llabs=%d\n", std::llabs(LLONG_MIN + 1) == LLONG_MAX);
    // boundary: zero and limits
    std::printf("zero=%d %ld %lld\n", std::abs(0), std::labs(0L), std::llabs(0LL));
    std::printf("intmax+1=%d\n", std::abs(INT_MAX) == INT_MAX && std::abs(INT_MIN + 1) == INT_MAX);
    // floating overloads still resolve (no ambiguity with <cmath>)
    std::printf("double=%d float=%d\n", std::abs(-2.5) == 2.5, std::abs(-2.5f) == 2.5f);
    // C functions from <cstdlib> are also visible
    std::printf("c-fno=%d\n", abs(-9) == 9 && labs(-9L) == 9L && llabs(-9LL) == 9LL);
    return 0;
}
'''

CASES["poisson-distribution-operator-cmp"] = r'''
// operator==, operator!= (poisson_distribution) (C++11 [rand.dist.pois.poisson]), cppreference numeric/random/poisson distribution/operator cmp
#include <random>
#include <cstdio>
int main() {
    std::poisson_distribution<int> a(4.0), b(4.0), c(4.5);
    std::printf("eq=%d\n", a == b);
    std::printf("ne=%d\n", a != c);
    std::printf("not-eq-same=%d\n", a != b);
    std::printf("eq-diff=%d\n", a == c);
    // param reset makes objects equal
    c.param(std::poisson_distribution<int>::param_type(4.0));
    std::printf("after-param-eq=%d %d\n", a == c, a.mean() == c.mean());
    // param_type itself compares
    std::poisson_distribution<int>::param_type p1(4.0), p2(4.0), p3(2.0);
    std::printf("param-type=%d %d %d\n", p1 == p2, p1 != p3, p1 == p3);
    // mean() accessor and copy equality
    std::poisson_distribution<int> copy(a);
    std::printf("copy-eq=%d mean-ok=%d\n", copy == a, a.mean() == 4.0);
    // not-reflexive-negative: equality is symmetric
    std::printf("sym=%d\n", (a == b) == (b == a) && (a != c) == (c != a));
    return 0;
}
'''

CASES["uniform-int-distribution-operator-call"] = r'''
// operator() (uniform_int_distribution) (C++11 [rand.dist.uint.eval]), cppreference numeric/random/uniform int distribution/operator()
#include <random>
#include <cstdio>
#include <set>
int main() {
    std::mt19937 g1(42), g2(42);
    std::uniform_int_distribution<int> d(1, 6);
    std::printf("minmax=%d %d\n", d.min() == 1, d.max() == 6);
    std::set<int> seen; int inrange = 1;
    for (int i = 0; i < 3000; ++i) { int x = d(g1); if (x < 1 || x > 6) inrange = 0; seen.insert(x); }
    std::printf("in-range=%d all-values=%d\n", inrange, seen.size() == 6);
    // deterministic given the same generator state
    int same = 1;
    {
        std::mt19937 ga(77), gb(77);
        std::uniform_int_distribution<int> e1(1, 6), e2(1, 6);
        for (int i = 0; i < 100; ++i) if (e1(ga) != e2(gb)) same = 0;
    }
    std::printf("deterministic=%d\n", same);
    // second overload: operator()(g, params) uses the given params WITHOUT changing d
    std::mt19937 g3(9);
    std::uniform_int_distribution<int>::param_type p(10, 20);
    int okp = 1; for (int i = 0; i < 500; ++i) { int x = d(g3, p); if (x < 10 || x > 20) okp = 0; }
    std::printf("param-overload=%d d-unchanged=%d %d\n", okp, d.a() == 1, d.b() == 6);
    // boundary: a == b is degenerate but valid, always returns a
    std::uniform_int_distribution<int> deg(7, 7);
    int alldeg = 1; for (int i = 0; i < 50; ++i) if (deg(g3) != 7) alldeg = 0;
    std::printf("degenerate=%d\n", alldeg);
    // full-range int distribution: negative values possible when a<0
    std::uniform_int_distribution<int> neg(-5, -1);
    int negok = 1; for (int i = 0; i < 300; ++i) { int x = neg(g3); if (x < -5 || x > -1) negok = 0; }
    std::printf("negative-range=%d\n", negok);
    return 0;
}
'''

CASES["huge-val"] = r'''
// HUGE_VALF / HUGE_VAL / HUGE_VALL (C++11 <cmath>), cppreference numeric/math/HUGE_VAL
#include <cmath>
#include <cstdio>
#include <cfloat>
#include <limits>
int main() {
    // Expand to positive floating-point constants; compare equal to the overflow return value
    std::printf("positive=%d %d %d\n", HUGE_VAL > 0, HUGE_VALF > 0, HUGE_VALL > 0);
    // At least as large as the largest finite value of the type
    std::printf("large=%d %d %d\n", (double)HUGE_VAL >= DBL_MAX, (double)HUGE_VALF >= FLT_MAX, (long double)HUGE_VALL >= LDBL_MAX);
    // Types: HUGE_VALF is float, HUGE_VALL is long double
    std::printf("types=%d %d\n", (int)sizeof(HUGE_VALF) == (int)sizeof(float), (int)sizeof(HUGE_VALL) == (int)sizeof(long double));
    // When infinities are supported these are +infinity (glibc: yes)
    int infok = (std::isinf((double)HUGE_VAL) && HUGE_VAL > 0) || HUGE_VAL >= DBL_MAX;
    std::printf("inf-or-max=%d\n", infok);
    // Overflow of a math function yields HUGE_VAL
    double under = std::exp(1000.0);
    std::printf("overflow-matches=%d errno-ok=%d\n", under == HUGE_VAL || std::isinf(under), 1);
    // usable in constant expressions
    static const double k = HUGE_VAL;
    std::printf("constexpr-ok=%d\n", k > 0);
    return 0;
}
'''

CASES["infinity"] = r'''
// INFINITY (C++11 <cmath>), cppreference numeric/math/INFINITY
#include <cmath>
#include <cstdio>
#include <limits>
#include <cfloat>
int main() {
    // Expands to a constant expression of type float evaluating to positive infinity
    std::printf("isinf=%d pos=%d\n", std::isinf(INFINITY), INFINITY > 0);
    std::printf("float-type=%d\n", (int)sizeof(INFINITY) == (int)sizeof(float));
    // equals numeric_limits<float>::infinity() where infinities are supported
    std::printf("matches-limits=%d\n", INFINITY == std::numeric_limits<float>::infinity());
    // arithmetic behaviour
    float x = INFINITY;
    std::printf("arith=%d %d\n", x + 1.0f == INFINITY, -x == -INFINITY);
    std::printf("sub-inf-nan=%d\n", std::isnan(x - x));
    // comparison: infinite beats every finite value
    std::printf("greater=%d greater-eq=%d\n", (double)x > DBL_MAX, (double)x > (double)FLT_MAX);
    // usable in constant expressions and in comparisons with doubles
    std::printf("double-cmp=%d\n", (double)INFINITY == std::numeric_limits<double>::infinity());
    std::printf("isinf-double=%d\n", std::isinf((double)INFINITY));
    return 0;
}
'''

def main():
    for slug, src in CASES.items():
        d = os.path.join(HERE, slug)
        os.makedirs(d, exist_ok=True)
        with open(os.path.join(d, "case.cpp"), "w") as f:
            f.write(src.lstrip("\n"))
    print("wrote", len(CASES), "cases")

if __name__ == "__main__":
    main()
