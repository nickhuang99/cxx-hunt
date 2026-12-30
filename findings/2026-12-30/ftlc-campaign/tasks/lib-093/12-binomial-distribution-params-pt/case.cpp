#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::binomial_distribution<int> d(10, 0.4);
    std::printf("t=%d\n", (int)(d.t()));
    std::printf("p=%.3f\n", (double)(d.p()));
    return 0;
}
