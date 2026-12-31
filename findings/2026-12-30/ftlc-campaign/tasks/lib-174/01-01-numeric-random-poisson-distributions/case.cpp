#include <random>
#include <cstdio>
int main() {
    std::poisson_distribution<int> p(4.0);
    std::exponential_distribution<double> e(1.5);
    std::gamma_distribution<double> g(2.0, 1.0);
    std::weibull_distribution<double> w(1.0, 1.0);
    std::extreme_value_distribution<double> x(0.0, 1.0);
    std::mt19937 gen(3);
    std::printf("poisson_ok=%d\n", (int)(p(gen) >= 0 && e(gen) >= 0.0 && g(gen) >= 0.0 && w(gen) >= 0.0 && (x(gen) == x(gen))));
    return 0;
}
