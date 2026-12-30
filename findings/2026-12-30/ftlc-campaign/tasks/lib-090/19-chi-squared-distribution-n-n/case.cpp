#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::chi_squared_distribution<double> d(3.5);
    std::printf("n=%.3f\n", (double)(d.n()));
    return 0;
}
