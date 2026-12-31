#include <cmath>
#include <cfenv>
#include <cstdio>
int main() {
    std::fesetround(FE_TONEAREST);
    double a = std::nearbyint(2.5);
    double b = std::nearbyint(-2.5);
    std::printf("a=%.12f b=%.12f\n", a, b);
    return 0;
}
