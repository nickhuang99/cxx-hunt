#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::cauchy_distribution<double> a(0.5, 2.0), b(0.5, 2.0);
    std::cauchy_distribution<double> c(0.5, 2.0);
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
