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
