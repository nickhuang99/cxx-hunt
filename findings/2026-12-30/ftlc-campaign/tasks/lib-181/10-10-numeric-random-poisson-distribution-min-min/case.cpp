#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::poisson_distribution<int> d(4.0);
    std::poisson_distribution<int>::result_type lo = d.min(); std::poisson_distribution<int>::result_type hi = d.max();
    std::poisson_distribution<int> d2(4.0);
    std::printf("lo_le_hi=%d stable=%d\n", (int)(lo <= hi), (int)(d2.min() == lo && d2.max() == hi));
    return 0;
}
