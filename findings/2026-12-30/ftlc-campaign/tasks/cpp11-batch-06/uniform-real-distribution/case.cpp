// uniform_real_distribution (C++11 [rand.dist.uni.real])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(4242);
    std::uniform_real_distribution<double> d(0.0, 1.0);
    int bad = 0; double sum = 0;
    for (int i = 0; i < 5000; ++i) { double x = d(g); if (!(x >= 0.0 && x < 1.0)) ++bad; sum += x; }
    std::printf("halfopen-bad=%d mean-band=%d\n", bad, sum / 5000.0 > 0.45 && sum / 5000.0 < 0.55);
    std::printf("ab-ok=%d\n", d.a() == 0.0 && d.b() == 1.0);
    std::uniform_real_distribution<double> neg(-2.0, -1.0);
    double x = neg(g);
    std::printf("neg-inrange=%d\n", x >= -2.0 && x < -1.0);
    std::uniform_real_distribution<float> f(0.0f, 2.0f);
    float y = f(g);
    std::printf("float-inrange=%d\n", y >= 0.0f && y < 2.0f);
    // param reset
    d.param(std::uniform_real_distribution<double>::param_type(10.0, 11.0));
    double z = d(g);
    std::printf("reparam-inrange=%d\n", z >= 10.0 && z < 11.0);
    return 0;
}
