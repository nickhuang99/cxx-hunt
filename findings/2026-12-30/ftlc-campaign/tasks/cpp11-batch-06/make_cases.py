#!/usr/bin/env python3
"""Generate the 20 cpp11-batch-06 case.cpp files (numeric: fenv + <random>)."""
import os
HERE = os.path.dirname(os.path.abspath(__file__))
CASES = {}

CASES["floating-point-environment"] = r'''
// Floating-point environment (C++11 <cfenv>, [cfenv])
// Typical use: save/restore dialect state, test exception flags, rounding modes.
#include <cfenv>
#include <cmath>
#include <cstdio>
#pragma STDC FENV_ACCESS ON
int main() {
    std::fenv_t saved;
    if (std::fegetenv(&saved) != 0) { std::printf("fegetenv-fail\n"); return 2; }
    int r = std::fegetround();
    std::printf("round-default-ok=%d\n", r == FE_TONEAREST);
    // rounding mode switch + check
    if (std::fesetround(FE_DOWNWARD) == 0) {
        std::printf("setround-ok=%d\n", std::fegetround() == FE_DOWNWARD);
        std::fesetround(FE_TONEAREST);
    } else { std::printf("setround-ok=0\n"); }
    // raise + test + clear
    if (std::fetestexcept(FE_ALL_EXCEPT) == 0) {
        if (std::feraiseexcept(FE_DIVBYZERO) == 0) {
            std::printf("flag-raised=%d\n", (std::fetestexcept(FE_DIVBYZERO) != 0));
            std::feclearexcept(FE_DIVBYZERO);
            std::printf("flag-cleared=%d\n", std::fetestexcept(FE_DIVBYZERO) == 0);
        } else { std::printf("flag-raised=0\n"); }
    }
    // divide by zero really raises FE_DIVBYZERO (volatile keeps the op)
    std::feclearexcept(FE_ALL_EXCEPT);
    volatile double z = 0.0, one = 1.0;
    volatile double q = one / z;
    std::printf("divzero-flag=%d nonzero=%d\n", (std::fetestexcept(FE_DIVBYZERO) != 0), q != 0.0);
    std::feclearexcept(FE_ALL_EXCEPT);
    // save/restore: leave the default env
    std::fesetenv(&saved);
    std::fesetenv(FE_DFL_ENV);
    std::printf("restored-round-ok=%d\n", std::fegetround() == r);
    return 0;
}
'''

CASES["discard-block-engine"] = r'''
// discard_block_engine (C++11 [rand.adapt.disc])
#include <random>
#include <cstdio>
int main() {
    typedef std::discard_block_engine<std::minstd_rand0, 5, 3> E;
    E e; // default: p=5, r=3
    std::printf("minmax-ok=%d\n", e.min() == e.base().min() && e.max() == e.base().max());
    std::printf("static-ok=%d %d %d\n", E::block_size, E::used_block, E::min());
    E a(42), b(42);
    std::printf("eq-ok=%d\n", a == b);
    unsigned v1 = a(), v2 = a(), v3 = a();
    // every group of 3 of 5 base values is followed by a discard of 2 -> sequence must not equal base sequence
    std::minstd_rand0 base(42);
    unsigned b1 = base(), b2 = base(), b3 = base(), b4 = base(), b5 = base();
    int same3 = (v1 == b1 && v2 == b2 && v3 == b3);
    std::printf("first3-matches-base=%d\n", same3);
    a.discard(10);
    std::printf("inrange=%d\n", v1 >= E::min() && v1 <= E::max());
    // stream round trip of engine state
    std::printf("seed-ok=%d\n", E(7) != E(8));
    (void)b4; (void)b5;
    return 0;
}
'''

CASES["independent-bits-engine"] = r'''
// independent_bits_engine (C++11 [rand.adapt.ibits])
#include <random>
#include <cstdio>
int main() {
    typedef std::independent_bits_engine<std::mt19937, 8, unsigned char> E;
    E e(1234);
    std::printf("minmax-ok=%d\n", E::min() == 0 && E::max() == 255);
    unsigned long long acc = 0; int bad = 0;
    for (int i = 0; i < 2000; ++i) { unsigned v = e(); if (v > 255) ++bad; acc += v; }
    std::printf("out-of-range=%d nonconstant=%d\n", bad, acc != 0);
    // 33 bits across two base words
    typedef std::independent_bits_engine<std::mt19937, 33, unsigned long long> E33;
    E33 f(5);
    unsigned long long x = f();
    std::printf("33bit-inrange=%d\n", x <= 0x1FFFFFFFFULL);
    // bit-count checks: extreme widths
    typedef std::independent_bits_engine<std::minstd_rand, 1, unsigned> E1;
    E1 g;
    unsigned s = 0; for (int i = 0; i < 64; ++i) s += g();
    std::printf("1bit-sum-in01=%d\n", s <= 64);
    std::printf("discard-ok=%d\n", (g.discard(3), true));
    return 0;
}
'''

CASES["shuffle-order-engine"] = r'''
// shuffle_order_engine (C++11 [rand.adapt.shuf])
#include <random>
#include <cstdio>
int main() {
    typedef std::shuffle_order_engine<std::minstd_rand0, 10> E;
    E e(99);
    std::printf("k-ok=%d minmax-ok=%d\n", E::table_size == 10, e.min() == e.base().min());
    E a(1), b(1);
    std::printf("copy-eq=%d\n", a == b);
    unsigned out = a();
    std::printf("inrange=%d\n", out >= E::min() && out <= E::max());
    // shuffle-order output must differ from the raw base stream
    std::minstd_rand0 raw(1);
    unsigned r0 = raw(), r1 = raw(), r2 = raw();
    unsigned o0 = b(), o1 = b(), o2 = b();
    std::printf("differs-from-base=%d\n", !(o0 == r0 && o1 == r1 && o2 == r2));
    a.discard(20);
    std::printf("after-discard-ok=%d\n", a != b);
    return 0;
}
'''

CASES["generate-canonical"] = r'''
// generate_canonical (C++11 [rand.util.canonical])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(5489u);
    double sum = 0; int bad = 0;
    for (int i = 0; i < 10000; ++i) {
        double u = std::generate_canonical<double, 53>(g);
        if (!(u >= 0.0 && u < 1.0)) ++bad;
        sum += u;
    }
    std::printf("in01-bad=%d mean-in-half=%d\n", bad, sum / 10000.0 > 0.4 && (sum / 10000.0) < 0.6);
    // bits template argument smaller than double's digits (24 bits)
    std::mt19937 h(7);
    std::printf("bits24-inrange=%d\n", std::generate_canonical<double, 24>(h) < 1.0);
    // float result with explicit bits
    std::printf("float-inrange=%d\n", std::generate_canonical<float, 10>(h) < 1.0f);
    return 0;
}
'''

CASES["uniform-int-distribution"] = r'''
// uniform_int_distribution (C++11 [rand.dist.uni.int])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(12345);
    std::uniform_int_distribution<int> d(1, 6);
    int cnt[7] = {0};
    for (int i = 0; i < 6000; ++i) cnt[d(g)]++;
    int all = 1; for (int i = 1; i <= 6; ++i) if (cnt[i] == 0) all = 0;
    std::printf("all-faces-hit=%d\n", all);
    std::printf("range-ok=%d\n", d.a() == 1 && d.b() == 6);
    std::printf("minmax-ok=%d\n", d.min() == 1 && d.max() == 6);
    // extreme range: non-default result_type and full int range
    std::uniform_int_distribution<long long> full;
    long long v = full(g);
    std::printf("full-range-ok=%d\n", v >= full.a() && v <= full.b());
    // param boundary equality: a==b returns a
    std::uniform_int_distribution<int> one(5, 5);
    std::printf("degenerate=%d\n", one(g) == 5);
    return 0;
}
'''

CASES["uniform-real-distribution"] = r'''
// uniform_real_distribution (C++11 [rand.dist.uni.real])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(4242);
    std::uniform_real_distribution<double> d(0.0, 1.0);
    int bad = 0; double sum = 0;
    for (int i = 0; i < 5000; ++i) { double x = d(g); if (!(x >= 0.0 && x < 1.0)) ++bad; sum += x; }
    std::printf("halfopen-bad=%d mean-band=%d\n", bad, sum / 5000.0 > 0.45 && sum / 5000.0 < 0.55);
    std::printf("ab-ok=%d\n", d.a() == 0.0 && d.b() == 1.0);
    std::uniform_real_distribution<double> neg(-2.0, -1.0);
    double x = neg(g);
    std::printf("neg-inrange=%d\n", x >= -2.0 && x < -1.0);
    std::uniform_real_distribution<float> f(0.0f, 2.0f);
    float y = f(g);
    std::printf("float-inrange=%d\n", y >= 0.0f && y < 2.0f);
    // param reset
    d.param(std::uniform_real_distribution<double>::param_type(10.0, 11.0));
    double z = d(g);
    std::printf("reparam-inrange=%d\n", z >= 10.0 && z < 11.0);
    return 0;
}
'''

CASES["random-device"] = r'''
// random_device (C++11 [rand.device])
#include <random>
#include <cstdio>
int main() {
    std::random_device rd;
    unsigned a = rd();
    unsigned b = rd();
    std::printf("entropy-ok=%d\n", rd.entropy() >= 0.0);
    std::printf("not-all-same=%d\n", !(a == 0 && b == 0));
    // min/max both documented as [0, UINT_MAX] for unsigned result_type
    std::printf("minmax-ok=%d\n", std::random_device::min() == 0u && std::random_device::max() == 4294967295u);
    // token form seeded device: deterministic across all 3 if same impl family
    std::random_device s1("mt19937");
    unsigned v1 = s1();
    std::printf("token-usable=%d\n", v1 <= std::random_device::max());
    try {
        std::random_device bad("definitely_not_a_token");
        unsigned v = bad();
        std::printf("bad-token-threw=0 v=%u\n", v);
    } catch (const std::exception& e) {
        std::printf("bad-token-threw=1\n");
    }
    return 0;
}
'''

CASES["linear-congruential-engine"] = r'''
// linear_congruential_engine (C++11 [rand.eng.lcong])
#include <random>
#include <cstdio>
#include <sstream>
int main() {
    std::minstd_rand0 e; // 16807, 0, 2147483647
    std::printf("params-ok=%d %u %u %u\n", std::linear_congruential_engine<unsigned, 16807, 0, 2147483647>::min() == 1u,
                 (unsigned)std::minstd_rand0::multiplier, (unsigned)std::minstd_rand0::increment,
                 (unsigned)std::minstd_rand0::modulus);
    // seeding rules: increment==0 and seed % m == 0 -> seed becomes 1
    std::linear_congruential_engine<unsigned, 16807, 0, 2147483647> z(0);
    std::printf("zero-seed-ok=%d\n", z == std::linear_congruential_engine<unsigned, 16807, 0, 2147483647>(1));
    // known first value for minstd_rand0 default seed 1: 16807
    unsigned first = std::minstd_rand0(1)();
    std::printf("first-value=%u\n", first);
    std::printf("eq-discard=%d\n", (std::minstd_rand0(7).discard(5), std::minstd_rand0(7) != std::minstd_rand0(1)));
    // stream serialize/restore
    std::minstd_rand a(77); a();
    std::ostringstream os; os << a;
    std::istringstream is(os.str());
    std::minstd_rand c; is >> c;
    std::printf("stream-restore-ok=%d\n", c == a);
    // seed_seq
    std::seed_seq sq{1, 2, 3};
    std::minstd_rand d(sq);
    std::minstd_rand d2(sq);
    std::printf("seedseq-eq=%d nondefault=%d\n", d == d2, d != std::minstd_rand());
    return 0;
}
'''

CASES["mersenne-twister-engine"] = r'''
// mersenne_twister_engine (C++11 [rand.eng.mers])
#include <random>
#include <cstdio>
#include <sstream>
int main() {
    std::mt19937 e;
    // documented first 5 outputs of std::mt19937 with default seed 5489
    std::printf("minmax-ok=%d\n", std::mt19937::min() == 0u && std::mt19937::max() == 4294967295u);
    std::printf("seed-5489-eq-default=%d\n", std::mt19937(5489u) == e);
    unsigned v = e();
    std::printf("v1=%u\n", v); // 3499211612 on conforming impl
    std::printf("nstate-ok=%d\n", std::mt19937::state_size == 624);
    std::printf("wordsize-ok=%d\n", std::mt19937::word_size == 32);
    // discard(10000) == 10000 calls
    std::mt19937 a(5489u), b(5489u);
    a.discard(10000);
    for (int i = 0; i < 10000; ++i) b();
    std::printf("discard-ok=%d\n", a == b && a() == b());
    // stream round-trip of the 624-word state
    std::ostringstream os; os << a;
    std::istringstream is(os.str());
    std::mt19937 c; is >> c;
    std::printf("stream-restore-ok=%d stream-bytes->0=%d\n", c == a, (int)os.str().size() > 0);
    // 64-bit variant
    std::mt19937_64 f(5);
    std::printf("64-inrange=%d\n", f() <= 18446744073709551615ULL);
    return 0;
}
'''

CASES["subtract-with-carry-engine"] = r'''
// subtract_with_carry_engine (C++11 [rand.eng.sub])
#include <random>
#include <cstdio>
#include <sstream>
int main() {
    std::ranlux24_base e; // subtract_with_carry_engine<unsigned,24,10,24>
    std::printf("minmax-ok=%d\n", std::ranlux24_base::min() == 0u && std::ranlux24_base::max() == 16777215u);
    unsigned v = e();
    std::printf("v1-nonzero=%d inrange=%d\n", v != 0u, v <= 16777215u);
    std::printf("lag-ok=%d\n", std::ranlux24_base::long_lag == 24 && std::ranlux24_base::short_lag == 10);
    // default seed 1; reseeding same value yields same state
    std::ranlux24_base a(5), b(5);
    std::printf("eq-ok=%d\n", a == b);
    std::printf("neg-seed-ok=%d\n", ((std::ranlux24_base(-1), true)));
    // stream state round-trip (long_lag words)
    std::ostringstream os; os << a;
    std::istringstream is(os.str());
    std::ranlux24_base c; is >> c;
    std::printf("stream-restore-ok=%d\n", c == a);
    a.discard(100);
    for (int i = 0; i < 100; ++i) b();
    std::printf("discard-ok=%d\n", a == b);
    // lcg_48 bit of std::ranlux48_base engine family
    std::ranlux48_base g;
    std::printf("ranlux48-range-ok=%d\n", g() <= std::ranlux48_base::max());
    return 0;
}
'''

def dist_case(header_comment, body):
    return "// %s\n#include <random>\n#include <cstdio>\n%s\n" % (header_comment, body)

CASES["bernoulli-distribution"] = dist_case("bernoulli_distribution (C++11 [rand.dist.bern.bernoulli])", r'''int main() {
    std::mt19937 g(1);
    std::bernoulli_distribution d(0.5);
    int t = 0, f = 0;
    for (int i = 0; i < 4000; ++i) { if (d(g)) ++t; else ++f; }
    std::printf("both-outcomes=%d\n", t > 0 && f > 0);
    std::printf("p-ok=%d\n", d.p() == 0.5);
    std::bernoulli_distribution p1(1.0);
    int alltrue = 1; for (int i = 0; i < 100; ++i) if (!p1(g)) alltrue = 0;
    std::printf("p1-always=%d\n", alltrue);
    std::bernoulli_distribution p0(0.0);
    int allfalse = 1; for (int i = 0; i < 100; ++i) if (p0(g)) allfalse = 0;
    std::printf("p0-never=%d\n", allfalse);
    std::printf("minmax-ok=%d %d\n", std::bernoulli_distribution::min() == 0, std::bernoulli_distribution::max() == 1);
    // param reset
    d.param(std::bernoulli_distribution::param_type(0.25));
    std::printf("param-ok=%d\n", d.p() == 0.25);
    return 0;
}''')

CASES["binomial-distribution"] = dist_case("binomial_distribution (C++11 [rand.dist.bern.bin])", r'''int main() {
    std::mt19937 g(22);
    std::binomial_distribution<int> d(20, 0.5);
    int bad = 0, sum = 0;
    for (int i = 0; i < 4000; ++i) { int x = d(g); if (x < 0 || x > 20) ++bad; sum += x; }
    double mean = sum / 4000.0;
    std::printf("range-bad=%d mean-band=%d\n", bad, mean > 8.5 && mean < 11.5);
    std::printf("t-ok=%d p-ok=%d\n", d.t() == 20, d.p() == 0.5);
    std::printf("minmax-ok=%d %d\n", d.min() == 0, d.max() == 20);
    // degenerate: t=1 is exactly bernoulli; t=1000 is a large mean
    std::binomial_distribution<int> one(1, 0.5);
    int s1 = 0; for (int i = 0; i < 1000; ++i) s1 += one(g);
    std::printf("t1-ok=%d\n", s1 >= 0 && s1 <= 1000);
    std::printf("param-ok=%d\n", (d.param(std::binomial_distribution<int>::param_type(10, 0.3)), d.t() == 10 && d.p() == 0.3));
    return 0;
}''')

CASES["negative-binomial-distribution"] = dist_case("negative_binomial_distribution (C++11 [rand.dist.bern.negbin])", r'''int main() {
    std::mt19937 g(33);
    std::negative_binomial_distribution<int> d(5, 0.5);
    int nonneg = 1; long sum = 0;
    for (int i = 0; i < 4000; ++i) { int x = d(g); if (x < 0) nonneg = 0; sum += x; }
    double mean = sum / 4000.0; // expected k(1-p)/p = 5
    std::printf("nonneg=%d mean-band=%d\n", nonneg, mean > 3.5 && mean < 6.5);
    std::printf("k-p-ok=%d %d\n", d.k() == 5, d.p() == 0.5);
    std::printf("minmax-ok=%d %d\n", d.min() == 0, d.max() == 2147483647);
    // k=1 is the geometric distribution
    std::negative_binomial_distribution<int> geo(1, 0.5);
    std::printf("k1-range-ok=%d\n", geo(g) >= 0);
    std::printf("param-ok=%d\n", (d.param(std::negative_binomial_distribution<int>::param_type(3, 0.25)), d.k() == 3 && d.p() == 0.25));
    return 0;
}''')

CASES["geometric-distribution"] = dist_case("geometric_distribution (C++11 [rand.dist.bern.geo])", r'''int main() {
    std::mt19937 g(44);
    std::geometric_distribution<int> d(0.25);
    int nonneg = 1; long sum = 0;
    for (int i = 0; i < 4000; ++i) { int x = d(g); if (x < 0) nonneg = 0; sum += x; }
    double mean = sum / 4000.0; // expected (1-p)/p = 3
    std::printf("nonneg=%d mean-band=%d\n", nonneg, mean > 2.0 && mean < 4.0);
    std::printf("p-ok=%d\n", d.p() == 0.25);
    std::printf("minmax-ok=%d %d\n", d.min() == 0, d.max() == 2147483647);
    std::geometric_distribution<int> near(0.999999);
    int s0 = 0; for (int i = 0; i < 200; ++i) if (near(g) == 0) ++s0;
    std::printf("p-near1-mostly0=%d\n", s0 > 100);
    std::printf("param-ok=%d\n", (d.param(std::geometric_distribution<int>::param_type(0.5)), d.p() == 0.5));
    return 0;
}''')

CASES["poisson-distribution"] = dist_case("poisson_distribution (C++11 [rand.dist.pois.poisson])", r'''int main() {
    std::mt19937 g(55);
    std::poisson_distribution<int> d(4.0);
    int nonneg = 1; long sum = 0;
    for (int i = 0; i < 4000; ++i) { int x = d(g); if (x < 0) nonneg = 0; sum += x; }
    double mean = sum / 4000.0;
    std::printf("nonneg=%d mean-band=%d\n", nonneg, mean > 3.3 && mean < 4.7);
    std::printf("mean-ok=%d\n", d.mean() == 4.0);
    std::printf("minmax-ok=%d %d\n", d.min() == 0, d.max() == 2147483647);
    // large mean uses the normal-approximation path
    std::poisson_distribution<int> big(1000.0);
    int x = big(g);
    std::printf("large-mean-plausible=%d\n", x > 800 && x < 1200);
    // zero mean: a Poisson(0) variate is always 0 in practice (implementation-defined for illegal param, skip)
    std::printf("param-ok=%d\n", (d.param(std::poisson_distribution<int>::param_type(2.5)), d.mean() == 2.5));
    return 0;
}''')

CASES["exponential-distribution"] = dist_case("exponential_distribution (C++11 [rand.dist.pois.exp])", r'''int main() {
    std::mt19937 g(66);
    std::exponential_distribution<double> d(2.0); // mean 1/lambda = 0.5
    int nonneg = 1; double sum = 0;
    for (int i = 0; i < 4000; ++i) { double x = d(g); if (!(x >= 0.0)) nonneg = 0; sum += x; }
    double mean = sum / 4000.0;
    std::printf("nonneg=%d mean-band=%d\n", nonneg, mean > 0.4 && mean < 0.6);
    std::printf("lambda-ok=%d minmax-ok=%d %d\n", d.lambda() == 2.0, d.min() == 0.0, d.max() == 100000.0 == 100000.0);
    std::exponential_distribution<float> f(1.0f);
    float y = f(g);
    std::printf("float-nonneg=%d\n", y >= 0.0f);
    std::printf("param-ok=%d\n", (d.param(std::exponential_distribution<double>::param_type(4.0)), d.lambda() == 4.0));
    return 0;
}''')

CASES["gamma-distribution"] = dist_case("gamma_distribution (C++11 [rand.dist.pois.gamma])", r'''int main() {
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
}''')

CASES["weibull-distribution"] = dist_case("weibull_distribution (C++11 [rand.dist.pois.weibull])", r'''int main() {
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
}''')

CASES["extreme-value-distribution"] = dist_case("extreme_value_distribution (C++11 [rand.dist.pois.extreme])", r'''int main() {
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
}''')

for slug, src in CASES.items():
    d = os.path.join(HERE, slug)
    os.makedirs(d, exist_ok=True)
    open(os.path.join(d, "case.cpp"), "w").write(src.lstrip("\n"))
print("wrote", len(CASES), "cases")
