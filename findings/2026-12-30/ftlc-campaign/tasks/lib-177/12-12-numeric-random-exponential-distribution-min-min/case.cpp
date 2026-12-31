#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::exponential_distribution<double> d(1.5);
    std::exponential_distribution<double>::result_type lo = d.min(); std::exponential_distribution<double>::result_type hi = d.max();
    std::exponential_distribution<double> d2(1.5);
    std::printf("lo_le_hi=%d stable=%d\n", (int)(lo <= hi), (int)(d2.min() == lo && d2.max() == hi));
    return 0;
}
