#include <cmath>
#include <cstdio>
int main() {
    volatile double x = 0.5; std::printf("cos=%.12f\n", std::cos(x));
    return 0;
}
