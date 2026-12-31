#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::shuffle_order_engine<std::minstd_rand0, 8> a(5);
    std::shuffle_order_engine<std::minstd_rand0, 8>::result_type hi = a.max(), v = a();
    std::printf("v_le_hi=%d max_stable=%d hi_gt_0=%d\n", (int)(v <= hi), (int)(hi == a.max()), (int)(hi > 0));
    return 0;
}
