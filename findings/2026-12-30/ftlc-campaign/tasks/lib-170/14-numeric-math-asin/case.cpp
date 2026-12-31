#include <cmath>
#include <cstdio>
int main() {
    volatile double x = 0.5; std::printf("asin=%.12f\n", std::asin(x));
    return 0;
}
