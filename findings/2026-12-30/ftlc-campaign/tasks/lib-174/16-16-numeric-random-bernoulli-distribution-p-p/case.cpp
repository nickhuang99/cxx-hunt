#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::bernoulli_distribution d(0.25);
    std::printf("p=%.3f\n", (double)(d.p()));
    return 0;
}
