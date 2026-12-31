#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::normal_distribution<double> a(1.5, 2.5), b(1.5, 2.5);
    std::normal_distribution<double> c(1.5, 2.5);
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
