#include <cmath>
#include <cstdio>
int main() {
    volatile double x = 0.5; std::printf("erfc=%.12f\n", std::erfc(x));
    return 0;
}
