#include <random>
#include <cstdio>
int main() {
    std::minstd_rand0 a(1); std::ranlux24_base b(1); std::mt19937 c(1); std::default_random_engine d(1);
    unsigned x = a(); unsigned y = b(); unsigned z = c(); unsigned w = d();
    std::printf("engines_ok=%d\n", (int)(x <= a.max() && y <= b.max() && z <= c.max() && w <= d.max()));
    return 0;
}
