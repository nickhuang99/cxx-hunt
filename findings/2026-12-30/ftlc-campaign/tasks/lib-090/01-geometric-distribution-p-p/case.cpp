#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::geometric_distribution<int> d(0.35);
    std::printf("p=%.3f\n", (double)(d.p()));
    return 0;
}
