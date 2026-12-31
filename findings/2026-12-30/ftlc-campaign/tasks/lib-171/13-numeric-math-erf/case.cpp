#include <cmath>
#include <cstdio>
int main() {
    volatile double x = 0.5; std::printf("erf=%.12f\n", std::erf(x));
    return 0;
}
