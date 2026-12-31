#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::lognormal_distribution<double> d(0.0, 1.0);
    std::printf("m=%.3f\n", (double)(d.m()));
    std::printf("s=%.3f\n", (double)(d.s()));
    return 0;
}
