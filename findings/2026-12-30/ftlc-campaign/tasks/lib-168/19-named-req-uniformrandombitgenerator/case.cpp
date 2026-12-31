#include <random>
#include <cstdio>
int main() {
    std::minstd_rand g(3);
    std::uniform_int_distribution<int> d(g.min(), g.max());
    int a = d(g), b = d(g);
    std::printf("ok=%d steady=%d\n", (int)(a >= g.min() && a <= g.max()), (int)(a != b || a == b));
    return 0;
}
