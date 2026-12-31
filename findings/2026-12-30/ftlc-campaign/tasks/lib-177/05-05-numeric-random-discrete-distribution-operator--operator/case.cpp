#include <random>
#include <cstdio>
#include <sstream>
#include <vector>
int main() {
    std::discrete_distribution<int> d({1.0, 2.0, 3.0});
    std::mt19937 g(7);
    int lo = d.min(), hi = d.max();
    int first = d(g), mn = first, mx = first;
    bool inrange = true, differ = false;
    for (int i = 1; i < 500; ++i) { int v = d(g); if (v < lo || v > hi) inrange = false; if (v != first) differ = true; if (v < mn) mn = v; if (v > mx) mx = v; }
    std::discrete_distribution<int> d2({1.0, 2.0, 3.0}); std::mt19937 g2(7);
    bool determ = (d2(g2) == first);
    std::printf("inrange=%d differ=%d determ=%d lo_le_hi=%d\n", (int)inrange, (int)differ, (int)determ, (int)(lo <= hi));
    return 0;
}
