#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::mt19937 a(7);
    std::mt19937::result_type hi = a.max(), v = a();
    std::printf("v_le_hi=%d max_stable=%d hi_gt_0=%d\n", (int)(v <= hi), (int)(hi == a.max()), (int)(hi > 0));
    return 0;
}
