#include <random>
#include <cstdio>
int main() {
    std::seed_seq sq{1u, 2u, 3u};
    unsigned long out[2] = {0, 0};
    sq.generate(out, out + 2);
    std::mt19937 g(sq);
    std::printf("g_ok=%d size=%d\n", (int)(g() <= g.max()), (int)sq.size());
    return 0;
}
