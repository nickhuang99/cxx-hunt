// generate_canonical (C++11 [rand.util.canonical])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(5489u);
    double sum = 0; int bad = 0;
    for (int i = 0; i < 10000; ++i) {
        double u = std::generate_canonical<double, 53>(g);
        if (!(u >= 0.0 && u < 1.0)) ++bad;
        sum += u;
    }
    std::printf("in01-bad=%d mean-in-half=%d\n", bad, sum / 10000.0 > 0.4 && (sum / 10000.0) < 0.6);
    // bits template argument smaller than double's digits (24 bits)
    std::mt19937 h(7);
    std::printf("bits24-inrange=%d\n", std::generate_canonical<double, 24>(h) < 1.0);
    // float result with explicit bits
    std::printf("float-inrange=%d\n", std::generate_canonical<float, 10>(h) < 1.0f);
    return 0;
}
