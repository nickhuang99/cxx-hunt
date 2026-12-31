#include <cmath>
#include <cstdio>
int main() {
    double a = std::copysign(2.0, -0.0);
    double b = std::copysign(-3.0, 1.0);
    std::printf("a=%.12f signbit_a=%d b=%.12f\n", a, (int)std::signbit(a), b);
    return 0;
}
