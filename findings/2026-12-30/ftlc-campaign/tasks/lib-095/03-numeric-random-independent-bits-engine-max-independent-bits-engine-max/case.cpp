#include <random>
#include <cstdio>
int main() {
    std::independent_bits_engine<std::mt19937, 32, unsigned int> e(7);
    unsigned long long mx = e.max();
    std::printf("max_eq_2p32m1=%d v_le_max=%d\n", (int)(mx == 0xFFFFFFFFull), (int)(e() <= mx));
    return 0;
}
