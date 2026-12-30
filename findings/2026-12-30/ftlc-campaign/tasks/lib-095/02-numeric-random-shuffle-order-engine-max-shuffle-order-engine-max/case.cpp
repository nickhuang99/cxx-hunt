#include <random>
#include <cstdio>
int main() {
    std::shuffle_order_engine<std::minstd_rand0, 8> e(5);
    unsigned long long mx = e.max();
    std::printf("max_le_base=%d v_le_max=%d\n", (int)(mx <= std::minstd_rand0::max()), (int)(e() <= mx));
    return 0;
}
