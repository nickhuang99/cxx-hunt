#include <random>
#include <cstdio>
int main() {
    std::discard_block_engine<std::ranlux24_base, 5, 2> e(11);
    unsigned long long mx = e.max(), lo = e.min();
    std::printf("max_stable=%d lo_le_hi=%d v_le_max=%d\n", (int)(mx == e.max()), (int)(lo <= mx), (int)(e() <= mx));
    return 0;
}
