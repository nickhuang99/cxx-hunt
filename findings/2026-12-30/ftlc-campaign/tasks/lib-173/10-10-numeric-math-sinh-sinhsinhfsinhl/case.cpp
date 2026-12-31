#include <cmath>
#include <cstdio>
int main() {
    double a = std::sinh(0.0), b = std::sinh(1.0);
    std::printf("zero=%.3f pos=%d\n", a, (int)(b > 0.0));
    return 0;
}
