#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::chi_squared_distribution<double> d(3.5);
    std::chi_squared_distribution<double>::result_type lo = d.min(); std::chi_squared_distribution<double>::result_type hi = d.max();
    std::chi_squared_distribution<double> d2(3.5);
    std::printf("lo_le_hi=%d stable=%d\n", (int)(lo <= hi), (int)(d2.min() == lo && d2.max() == hi));
    return 0;
}
