#include <random>
#include <cstdio>
int main() {
    std::mt19937 a(1), b(1);
    unsigned x = a(), y = b();
    std::printf("same=%d min=%u max=%u\n", (int)(x == y), std::mt19937::min(),
                std::mt19937::max());
    return 0;
}
