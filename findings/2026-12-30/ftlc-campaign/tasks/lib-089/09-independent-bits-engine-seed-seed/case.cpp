#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::independent_bits_engine<std::mt19937, 32, unsigned int> a(7);
    std::independent_bits_engine<std::mt19937, 32, unsigned int> b; b.seed(7);
    bool same = true;
    for (int i = 0; i < 100; ++i) if (a() != b()) same = false;
    std::printf("seed_same=%d\n", (int)same);
    return 0;
}
