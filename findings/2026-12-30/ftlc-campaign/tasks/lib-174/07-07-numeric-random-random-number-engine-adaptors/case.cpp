#include <random>
#include <cstdio>
int main() {
    std::discard_block_engine<std::ranlux24_base, 5, 2> a(11);
    std::independent_bits_engine<std::mt19937, 32, unsigned int> b(7);
    std::shuffle_order_engine<std::minstd_rand0, 8> c(5);
    unsigned x = a(); unsigned y = b(); unsigned z = c();
    std::printf("adaptors_ok=%d\n", (int)(x <= a.max() && y <= b.max() && z <= c.max()));
    return 0;
}
