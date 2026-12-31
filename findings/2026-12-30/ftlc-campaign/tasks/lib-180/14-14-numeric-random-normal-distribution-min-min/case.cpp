#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::normal_distribution<double> d(1.5, 2.5);
    std::normal_distribution<double>::result_type lo = d.min(); std::normal_distribution<double>::result_type hi = d.max();
    std::normal_distribution<double> d2(1.5, 2.5);
    std::printf("lo_le_hi=%d stable=%d\n", (int)(lo <= hi), (int)(d2.min() == lo && d2.max() == hi));
    return 0;
}
