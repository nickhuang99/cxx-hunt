#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discrete_distribution<int> d({1.0, 2.0, 3.0});
    std::stringstream ss;
    ss << d;
    std::discrete_distribution<int> e;
    ss >> e;
    std::mt19937 g1(21), g2(21);
    bool same = true;
    for (int i = 0; i < 100; ++i) if (d(g1) != e(g2)) same = false;
    std::printf("roundtrip_same=%d\n", (int)same);
    return 0;
}
