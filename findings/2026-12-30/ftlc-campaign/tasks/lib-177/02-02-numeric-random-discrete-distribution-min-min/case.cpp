#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discrete_distribution<int> d({1.0, 2.0, 3.0});
    std::discrete_distribution<int>::result_type lo = d.min(); std::discrete_distribution<int>::result_type hi = d.max();
    std::discrete_distribution<int> d2({1.0, 2.0, 3.0});
    std::printf("lo_le_hi=%d stable=%d\n", (int)(lo <= hi), (int)(d2.min() == lo && d2.max() == hi));
    return 0;
}
