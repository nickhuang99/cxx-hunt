#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::weibull_distribution<double> a(2.0, 1.5), b(2.0, 1.5);
    std::weibull_distribution<double> c(2.0, 1.5);
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
