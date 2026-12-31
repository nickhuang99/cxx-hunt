#include <random>
#include <cstdio>
int main() {
    std::bernoulli_distribution b(0.5);
    std::binomial_distribution<int> bi(4, 0.5);
    std::geometric_distribution<int> ge(0.25);
    std::negative_binomial_distribution<int> nb(2, 0.25);
    std::mt19937 g(3);
    int s = (int)b(g) + bi(g) + ge(g) + nb(g);
    std::printf("bernoulli_group=%d\n", (int)(s >= 0));
    return 0;
}
