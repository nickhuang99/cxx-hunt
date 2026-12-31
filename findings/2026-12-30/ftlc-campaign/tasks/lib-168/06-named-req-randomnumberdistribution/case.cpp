#include <random>
#include <cstdio>
int main() {
    std::uniform_int_distribution<int> d(1, 6);
    std::mt19937 g(42);
    int v = d(g);
    std::printf("in_range=%d a=%d b=%d min=%d max=%d\n", (int)(v >= 1 && v <= 6),
                d.a(), d.b(), d.min(), d.max());
    return 0;
}
