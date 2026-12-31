#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::poisson_distribution<int> d(4.0);
    std::printf("mean=%.3f\n", (double)(d.mean()));
    return 0;
}
