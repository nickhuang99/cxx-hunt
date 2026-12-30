#include <cmath>
#include <cstdio>
int main() {
    double r = std::tanh(0.5);
    std::printf("tanh=%.6f odd=%.6f pos=%d\n", r, std::tanh(-0.5), (int)(r > 0));
    return 0;
}
