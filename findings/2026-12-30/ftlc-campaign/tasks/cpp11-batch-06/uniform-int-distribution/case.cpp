// uniform_int_distribution (C++11 [rand.dist.uni.int])
#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(12345);
    std::uniform_int_distribution<int> d(1, 6);
    int cnt[7] = {0};
    for (int i = 0; i < 6000; ++i) cnt[d(g)]++;
    int all = 1; for (int i = 1; i <= 6; ++i) if (cnt[i] == 0) all = 0;
    std::printf("all-faces-hit=%d\n", all);
    std::printf("range-ok=%d\n", d.a() == 1 && d.b() == 6);
    std::printf("minmax-ok=%d\n", d.min() == 1 && d.max() == 6);
    // extreme range: non-default result_type and full int range
    std::uniform_int_distribution<long long> full;
    long long v = full(g);
    std::printf("full-range-ok=%d\n", v >= full.a() && v <= full.b());
    // param boundary equality: a==b returns a
    std::uniform_int_distribution<int> one(5, 5);
    std::printf("degenerate=%d\n", one(g) == 5);
    return 0;
}
