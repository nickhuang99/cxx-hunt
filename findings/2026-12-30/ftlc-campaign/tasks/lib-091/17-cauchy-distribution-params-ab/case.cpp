#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::cauchy_distribution<double> d(0.5, 2.0);
    std::printf("a=%.3f\n", (double)(d.a()));
    std::printf("b=%.3f\n", (double)(d.b()));
    return 0;
}
