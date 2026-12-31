#include <random>
#include <cstdio>
int main() {
    unsigned seeds[3] = {1u, 2u, 3u};
    std::seed_seq s(seeds, seeds + 3);
    unsigned out[4] = {0, 0, 0, 0};
    s.generate(out, out + 4);
    int nz = 0;
    for (int i = 0; i < 4; ++i) if (out[i] != 0) ++nz;
    std::printf("size=%zu nonzero=%d\n", s.size(), nz);
    return 0;
}
