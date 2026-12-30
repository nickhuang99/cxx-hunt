#include <random>
#include <cstdio>
int main() {
    std::fisher_f_distribution<double> d(2.5, 3.5);
    double hi = d.max();
    std::mt19937 g(1); double v = d(g);
    std::printf("max_finite_pos=%d v_le_hi=%d\n", (int)(hi > 0 && hi < 1e300), (int)(v <= hi));
    return 0;
}
