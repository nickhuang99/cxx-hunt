#include <cmath>
#include <cstdio>
int main() {
    double a = std::scalbn(1.5, 3);
    double b = std::scalbln(1.5, 2);
    std::printf("a=%.3f b=%.3f\n", a, b);
    return 0;
}
