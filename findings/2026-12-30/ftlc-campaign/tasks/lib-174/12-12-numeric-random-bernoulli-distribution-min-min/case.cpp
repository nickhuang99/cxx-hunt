#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::bernoulli_distribution d(0.25);
    std::bernoulli_distribution::result_type lo = d.min(); std::bernoulli_distribution::result_type hi = d.max();
    std::bernoulli_distribution d2(0.25);
    std::printf("lo_le_hi=%d stable=%d\n", (int)(lo <= hi), (int)(d2.min() == lo && d2.max() == hi));
    return 0;
}
