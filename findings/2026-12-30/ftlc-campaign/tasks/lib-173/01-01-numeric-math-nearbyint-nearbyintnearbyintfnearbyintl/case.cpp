#include <cmath>
#include <cstdio>
int main() {
    double a = std::nearbyint(2.5), b = std::nearbyint(-2.5);
    float f = std::nearbyint(3.5f); long double l = std::nearbyint(1.5L);
    std::printf("a=%.1f b=%.1f f=%.1f l=%.1f\n", a, b, (double)f, (double)l);
    return 0;
}
