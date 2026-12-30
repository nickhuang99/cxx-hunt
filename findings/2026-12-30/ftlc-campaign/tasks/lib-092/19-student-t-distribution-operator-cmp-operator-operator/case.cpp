#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::student_t_distribution<double> a(3.0), b(3.0);
    std::student_t_distribution<double> c(3.0);
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
