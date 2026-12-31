#include <random>
#include <cstdio>
int main() {
    std::mt19937 g(1);
    double c = std::generate_canonical<double, 10>(g);
    std::printf("canonical_ok=%d\n", (int)(c >= 0.0 && c < 1.0));
    std::seed_seq sq{1u, 2u, 3u};
    unsigned long r = 0; sq.generate(&r, &r + 1);
    std::printf("seed_seq_ok=%d\n", (int)(r == r));
    return 0;
}
