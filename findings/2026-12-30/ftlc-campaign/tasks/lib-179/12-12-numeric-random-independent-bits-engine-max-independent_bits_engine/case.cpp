#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::independent_bits_engine<std::mt19937, 32, unsigned int> a(7);
    std::independent_bits_engine<std::mt19937, 32, unsigned int>::result_type hi = a.max(), v = a();
    std::printf("v_le_hi=%d max_stable=%d hi_gt_0=%d\n", (int)(v <= hi), (int)(hi == a.max()), (int)(hi > 0));
    return 0;
}
