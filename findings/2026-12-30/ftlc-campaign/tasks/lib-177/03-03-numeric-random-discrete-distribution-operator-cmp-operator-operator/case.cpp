#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discrete_distribution<int> a({1.0, 2.0, 3.0}), b({1.0, 2.0, 3.0});
    std::discrete_distribution<int> c({1.0, 2.0, 3.0});
    std::mt19937 g(2); c(g);
    std::printf("fresh_eq=%d fresh_ne=%d self_eq=%d\n", (int)(a == b), (int)(a != c), (int)(a == a));
    return 0;
}
