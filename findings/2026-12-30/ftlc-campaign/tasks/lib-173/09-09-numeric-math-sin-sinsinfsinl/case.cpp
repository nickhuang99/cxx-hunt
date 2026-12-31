#include <cmath>
#include <cstdio>
int main() {
    double a = std::sin(0.0), b = std::sin(1.0);
    std::printf("zero=%.3f in01=%d\n", a, (int)(b > 0.0 && b < 1.0));
    return 0;
}
