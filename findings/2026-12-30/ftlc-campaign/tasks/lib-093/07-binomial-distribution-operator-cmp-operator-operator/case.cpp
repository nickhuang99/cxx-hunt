#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::binomial_distribution<int> a(10, 0.4), b(10, 0.4);
    std::binomial_distribution<int> c(10, 0.4);
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
