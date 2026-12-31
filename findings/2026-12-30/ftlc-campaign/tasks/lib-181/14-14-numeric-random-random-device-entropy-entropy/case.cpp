#include <random>
#include <cstdio>
int main() {
    std::random_device rd;
    double e = rd.entropy();
    std::printf("entropy_nonneg=%d\n", (int)(e >= 0.0));
    return 0;
}
