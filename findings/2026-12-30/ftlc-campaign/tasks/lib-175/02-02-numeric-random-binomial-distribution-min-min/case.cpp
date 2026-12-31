#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::binomial_distribution<int> d(10, 0.4);
    std::binomial_distribution<int>::result_type lo = d.min(); std::binomial_distribution<int>::result_type hi = d.max();
    std::binomial_distribution<int> d2(10, 0.4);
    std::printf("lo_le_hi=%d stable=%d\n", (int)(lo <= hi), (int)(d2.min() == lo && d2.max() == hi));
    return 0;
}
