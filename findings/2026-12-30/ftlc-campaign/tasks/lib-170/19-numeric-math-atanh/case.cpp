#include <cmath>
#include <cstdio>
int main() {
    volatile double x = 0.5; std::printf("atanh=%.12f\n", std::atanh(x));
    return 0;
}
