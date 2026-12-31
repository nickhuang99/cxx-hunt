#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::geometric_distribution<int> d(0.35);
    std::geometric_distribution<int>::result_type lo = d.min(); std::geometric_distribution<int>::result_type hi = d.max();
    std::geometric_distribution<int> d2(0.35);
    std::printf("lo_le_hi=%d stable=%d\n", (int)(lo <= hi), (int)(d2.min() == lo && d2.max() == hi));
    return 0;
}
