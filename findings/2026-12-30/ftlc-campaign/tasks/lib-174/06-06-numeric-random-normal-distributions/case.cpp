#include <random>
#include <cstdio>
int main() {
    std::normal_distribution<double> n(0.0, 1.0);
    std::lognormal_distribution<double> ln(0.0, 1.0);
    std::mt19937 g(3);
    double a = n(g), b = ln(g);
    std::printf("normal_finite=%d lognormal_pos=%d\n", (int)(a == a && a < 1e300), (int)(b > 0));
    return 0;
}
