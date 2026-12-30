#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::bernoulli_distribution d(0.25);
    std::mt19937 g(9);
    bool a = d(g), b = d(g);
    d.reset();
    std::mt19937 g2(9);
    bool c = d(g2);
    std::printf("reset_replays=%d sampled=%d\n", (int)(a == c), (int)(a == b));
    return 0;
}
