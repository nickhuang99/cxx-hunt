#include <cmath>
#include <cstdio>
int main() {
    double a = std::sqrt(9.0), b = std::sqrt(2.0);
    float f = std::sqrt(16.0f);
    std::printf("a=%.1f b_in=%d f=%.1f\n", a, (int)(b > 1.41 && b < 1.42), (double)f);
    return 0;
}
