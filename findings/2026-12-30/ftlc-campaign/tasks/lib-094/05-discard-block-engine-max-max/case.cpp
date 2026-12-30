#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discard_block_engine<std::ranlux24_base, 5, 2> a(11);
    std::discard_block_engine<std::ranlux24_base, 5, 2>::result_type hi = a.max(), v = a();
    std::printf("v_le_hi=%d max_stable=%d hi_gt_0=%d\n", (int)(v <= hi), (int)(hi == a.max()), (int)(hi > 0));
    return 0;
}
