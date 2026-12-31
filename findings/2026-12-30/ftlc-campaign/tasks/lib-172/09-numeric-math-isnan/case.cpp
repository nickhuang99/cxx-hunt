#include <cmath>
#include <cstdio>
int main() {
    volatile double nan = 0.0 / 0.0, one = 1.0;
    std::printf("nan=%d one=%d\n", (int)(std::isnan(nan) != 0), (int)(std::isnan(one) != 0));
    return 0;
}
