#include <cmath>
#include <cstdio>
int main() {
    double a = std::tan(0.0), b = std::tan(1.0);
    std::printf("zero=%.3f pos=%d\n", a, (int)(b > 1.0));
    return 0;
}
