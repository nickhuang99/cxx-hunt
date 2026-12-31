#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::fisher_f_distribution<double> d(2.5, 3.5);
    std::mt19937 g(9);
    double a = d(g); double b = d(g);
    d.reset();
    std::mt19937 g2(9);
    double c = d(g2);
    std::printf("reset_replays=%d sampled=%d\n", (int)(a == c), (int)(a == b));
    return 0;
}
