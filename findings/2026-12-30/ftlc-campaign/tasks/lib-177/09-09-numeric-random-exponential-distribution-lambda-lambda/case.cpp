#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::exponential_distribution<double> d(1.5);
    std::printf("lambda=%.3f\n", (double)(d.lambda()));
    return 0;
}
