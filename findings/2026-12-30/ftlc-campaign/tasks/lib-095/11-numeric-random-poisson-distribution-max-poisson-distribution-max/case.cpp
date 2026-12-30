#include <random>
#include <cstdio>
int main() {
    std::poisson_distribution<int> d(4.0);
    int hi = d.max();
    std::mt19937 g(1); int v = d(g);
    std::printf("hi_gt_0=%d v_le_hi=%d\n", (int)(hi > 0), (int)(v <= hi));
    return 0;
}
