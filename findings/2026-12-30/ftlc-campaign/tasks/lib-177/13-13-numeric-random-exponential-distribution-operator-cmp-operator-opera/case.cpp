#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::exponential_distribution<double> a(1.5), b(1.5);
    std::exponential_distribution<double> c(1.5);
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
