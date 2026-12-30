#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::bernoulli_distribution a(0.25), b(0.25);
    std::bernoulli_distribution c(0.25);
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
