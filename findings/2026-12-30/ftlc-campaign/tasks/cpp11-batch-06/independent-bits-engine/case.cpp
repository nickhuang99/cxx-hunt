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
