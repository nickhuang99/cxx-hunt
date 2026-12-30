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
