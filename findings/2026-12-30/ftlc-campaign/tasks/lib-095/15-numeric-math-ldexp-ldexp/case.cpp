#include <cmath>
#include <cstdio>
int main() {
    double r = std::ldexp(1.5, 3);
    std::printf("ldexp=%.1f\n", r);
    return 0;
}
