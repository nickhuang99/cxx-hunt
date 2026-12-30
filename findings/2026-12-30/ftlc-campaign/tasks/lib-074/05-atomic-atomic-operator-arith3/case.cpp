#include <atomic>
#include <cstdio>
int main() {
    std::atomic<unsigned> x(0x0F);
    unsigned a = (x &= 0x07);
    unsigned b = (x |= 0x30);
    unsigned c = (x ^= 0x01);
    std::printf("a=%u b=%u c=%u final=%u\n", a, b, c, x.load());
    return 0;
}
