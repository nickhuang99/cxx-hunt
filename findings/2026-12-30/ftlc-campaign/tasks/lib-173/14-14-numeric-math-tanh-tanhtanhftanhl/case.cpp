#include <cmath>
#include <cstdio>
int main() {
    double a = std::tanh(0.0), b = std::tanh(10.0);
    std::printf("zero=%.3f sat=%d\n", a, (int)(b > 0.9999 && b < 1.0));
    return 0;
}
