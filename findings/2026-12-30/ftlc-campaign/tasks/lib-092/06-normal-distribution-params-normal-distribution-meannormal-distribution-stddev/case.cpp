#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::normal_distribution<double> d(1.5, 2.5);
    std::printf("mean=%.3f\n", (double)(d.mean()));
    std::printf("stddev=%.3f\n", (double)(d.stddev()));
    return 0;
}
