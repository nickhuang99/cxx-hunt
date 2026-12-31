#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::chi_squared_distribution<double> d1(3.5);
    std::chi_squared_distribution<double> d2 = d1;
    std::chi_squared_distribution<double> d3(d1.param());
    std::mt19937 g1(5), g2(5);
    bool copy_same = true;
    for (int i = 0; i < 50; ++i) if (d1(g1) != d2(g2)) copy_same = false;
    std::printf("copy_same=%d eq_fresh=%d param_same=%d\n", (int)copy_same, (int)(d1 == d2), (int)(d3.param() == d1.param()));
    return 0;
}
