#include <random>
#include <cstdio>
int main() {
    std::bernoulli_distribution d(0.25);
    bool hi = d.max();
    std::mt19937 g(1); bool v = d(g);
    std::printf("max_true=%d gap=%d\n", (int)(hi == true), (int)(hi != v));
    return 0;
}
