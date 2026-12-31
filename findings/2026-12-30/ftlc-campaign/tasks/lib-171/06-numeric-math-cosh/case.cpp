#include <cmath>
#include <cstdio>
int main() {
    volatile double x = 0.5; std::printf("cosh=%.12f\n", std::cosh(x));
    return 0;
}
