#include <cmath>
#include <cstdio>
int main() {
    double r = std::sqrt(9.0);
    std::printf("sqrt=%.1f neg_nan=%d\n", r, (int)(std::sqrt(-1.0) < 0 || std::sqrt(-1.0) != std::sqrt(-1.0)));
    return 0;
}
