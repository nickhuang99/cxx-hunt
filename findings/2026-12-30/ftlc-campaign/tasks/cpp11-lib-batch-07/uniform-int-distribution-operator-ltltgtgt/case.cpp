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
