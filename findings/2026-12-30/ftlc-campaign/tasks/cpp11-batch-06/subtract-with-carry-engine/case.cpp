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
