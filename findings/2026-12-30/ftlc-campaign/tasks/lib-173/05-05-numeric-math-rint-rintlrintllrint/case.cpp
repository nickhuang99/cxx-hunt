#include <cmath>
#include <cstdio>
int main() {
    double a = std::rint(2.0), b = std::rint(3.0);
    long c = std::lrint(4.0);
    std::printf("a=%.1f b=%.1f c=%ld\n", a, b, c);
    return 0;
}
