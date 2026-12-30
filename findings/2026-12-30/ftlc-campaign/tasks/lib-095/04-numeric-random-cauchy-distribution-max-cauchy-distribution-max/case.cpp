#include <random>
#include <cstdio>
int main() {
    std::cauchy_distribution<double> d(0.5, 2.0);
    double hi = d.max(), v = d.param().b();
    std::printf("max_inf=%d v_le_hi=%d\n", (int)(hi > 1e300), (int)(v <= hi));
    return 0;
}
