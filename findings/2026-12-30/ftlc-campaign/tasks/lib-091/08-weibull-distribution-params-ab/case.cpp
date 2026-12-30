#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::weibull_distribution<double> d(2.0, 1.5);
    std::printf("a=%.3f\n", (double)(d.a()));
    std::printf("b=%.3f\n", (double)(d.b()));
    return 0;
}
