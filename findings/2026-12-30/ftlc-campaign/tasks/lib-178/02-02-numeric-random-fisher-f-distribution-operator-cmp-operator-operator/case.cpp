#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::fisher_f_distribution<double> a(2.5, 3.5), b(2.5, 3.5);
    std::fisher_f_distribution<double> c(2.5, 3.5);
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
