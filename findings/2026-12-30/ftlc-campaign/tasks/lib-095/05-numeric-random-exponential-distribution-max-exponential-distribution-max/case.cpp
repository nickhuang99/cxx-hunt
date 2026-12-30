#include <random>
#include <cstdio>
int main() {
    std::exponential_distribution<double> d(1.5);
    double hi = d.max();
    std::mt19937 g(1); double v = d(g);
    std::printf("max_inf=%d v_le_hi=%d\n", (int)(hi > 1e300), (int)(v <= hi));
    return 0;
}
