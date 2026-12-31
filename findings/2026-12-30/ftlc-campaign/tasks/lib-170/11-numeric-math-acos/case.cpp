#include <cmath>
#include <cstdio>
int main() {
    volatile double x = 0.5; std::printf("acos=%.12f\n", std::acos(x));
    return 0;
}
