#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::geometric_distribution<int> a(0.35), b(0.35);
    std::geometric_distribution<int> c(0.35);
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
