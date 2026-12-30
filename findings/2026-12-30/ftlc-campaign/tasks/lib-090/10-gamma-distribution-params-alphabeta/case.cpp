#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::gamma_distribution<double> d(2.0, 1.5);
    std::printf("alpha=%.3f\n", (double)(d.alpha()));
    std::printf("beta=%.3f\n", (double)(d.beta()));
    return 0;
}
