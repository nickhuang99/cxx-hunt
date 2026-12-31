#include <random>
#include <cstdio>
int main() {
    std::independent_bits_engine<std::mt19937, 8, unsigned> e(7);
    unsigned v = e();
    std::printf("le255=%d min=%u max=%u\n", (int)(v <= 255), e.min(), e.max());
    return 0;
}
