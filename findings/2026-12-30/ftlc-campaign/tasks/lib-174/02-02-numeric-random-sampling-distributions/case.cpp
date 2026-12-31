#include <random>
#include <cstdio>
int main() {
    std::discrete_distribution<int> d({1.0, 2.0, 3.0});
    double iv[3] = {0.0, 1.0, 2.0}; double wt[2] = {1.0, 3.0};
    std::piecewise_constant_distribution<double> pc(iv, iv + 3, wt);
    double dv[3] = {1.0, 3.0, 1.0};
    std::piecewise_linear_distribution<double> pl(iv, iv + 3, dv);
    std::mt19937 gen(3);
    int a = d(gen); double b = pc(gen), c = pl(gen);
    std::printf("sampling_ok=%d\n", (int)(a >= 0 && a <= 2 && b >= 0.0 && b < 2.0 && c >= 0.0 && c < 2.0));
    return 0;
}
