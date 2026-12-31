#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::fisher_f_distribution<double> d(2.5, 3.5);
    std::printf("m=%.3f\n", (double)(d.m()));
    std::printf("n=%.3f\n", (double)(d.n()));
    return 0;
}
