#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discrete_distribution<int> d({1.0, 2.0, 3.0});
    std::mt19937 g(9);
    int a = d(g); int b = d(g);
    d.reset();
    std::mt19937 g2(9);
    int c = d(g2);
    std::printf("reset_replays=%d sampled=%d\n", (int)(a == c), (int)(a == b));
    return 0;
}
