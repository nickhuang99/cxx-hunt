#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::independent_bits_engine<std::mt19937, 32, unsigned int> a(7); std::independent_bits_engine<std::mt19937, 32, unsigned int> b(7);
    a();
    a.discard(5);
    b();
    for (int i = 0; i < 5; ++i) b();
    bool same = true;
    for (int i = 0; i < 20; ++i) if (a() != b()) same = false;
    std::printf("discard_matches=%d\n", (int)same);
    return 0;
}
