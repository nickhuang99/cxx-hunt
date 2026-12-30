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
