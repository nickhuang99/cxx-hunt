#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::weibull_distribution<double> d(2.0, 1.5);
    std::weibull_distribution<double>::result_type lo = d.min(); std::weibull_distribution<double>::result_type hi = d.max();
    std::weibull_distribution<double> d2(2.0, 1.5);
    std::printf("lo_le_hi=%d stable=%d\n", (int)(lo <= hi), (int)(d2.min() == lo && d2.max() == hi));
    return 0;
}
