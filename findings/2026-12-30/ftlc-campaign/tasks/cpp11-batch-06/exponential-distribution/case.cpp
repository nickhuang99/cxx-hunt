// exponential_distribution (C++11 [rand.dist.pois.exp])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(66);
    std::exponential_distribution<double> d(2.0); // mean 1/lambda = 0.5
    int nonneg = 1; double sum = 0;
    for (int i = 0; i < 4000; ++i) { double x = d(g); if (!(x >= 0.0)) nonneg = 0; sum += x; }
    double mean = sum / 4000.0;
    std::printf("nonneg=%d mean-band=%d\n", nonneg, mean > 0.4 && mean < 0.6);
    std::printf("lambda-ok=%d minmax-ok=%d %d\n", d.lambda() == 2.0, d.min() == 0.0, d.max() == 100000.0 == 100000.0);
    std::exponential_distribution<float> f(1.0f);
    float y = f(g);
    std::printf("float-nonneg=%d\n", y >= 0.0f);
    std::printf("param-ok=%d\n", (d.param(std::exponential_distribution<double>::param_type(4.0)), d.lambda() == 4.0));
    return 0;
}
