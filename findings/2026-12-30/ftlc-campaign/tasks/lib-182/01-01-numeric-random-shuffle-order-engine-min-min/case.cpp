#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::shuffle_order_engine<std::minstd_rand0, 8> a(5);
    std::shuffle_order_engine<std::minstd_rand0, 8>::result_type lo = a.min(), v = a();
    std::printf("lo_le_v=%d min_stable=%d\n", (int)(lo <= v), (int)(lo == a.min()));
    return 0;
}
