#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::lognormal_distribution<double> d(0.0, 1.0);
    std::lognormal_distribution<double>::result_type lo = d.min(); std::lognormal_distribution<double>::result_type hi = d.max();
    std::lognormal_distribution<double> d2(0.0, 1.0);
    std::printf("lo_le_hi=%d stable=%d\n", (int)(lo <= hi), (int)(d2.min() == lo && d2.max() == hi));
    return 0;
}
