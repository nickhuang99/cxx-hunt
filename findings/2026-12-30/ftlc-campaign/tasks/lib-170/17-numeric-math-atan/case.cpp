#include <cmath>
#include <cstdio>
int main() {
    volatile double x = 0.5; std::printf("atan=%.12f\n", std::atan(x));
    return 0;
}
