#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::lognormal_distribution<double> a(0.0, 1.0), b(0.0, 1.0);
    std::lognormal_distribution<double> c(0.0, 1.0);
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
