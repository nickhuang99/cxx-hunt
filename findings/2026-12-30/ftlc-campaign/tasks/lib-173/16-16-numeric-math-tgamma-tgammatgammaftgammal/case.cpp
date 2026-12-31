#include <cmath>
#include <cstdio>
int main() {
    double a = std::tgamma(5.0), b = std::tgamma(1.0);
    std::printf("g5=%.1f g1=%.1f\n", a, b);
    return 0;
}
