#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::chi_squared_distribution<double> a(3.5), b(3.5);
    std::chi_squared_distribution<double> c(3.5);
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
