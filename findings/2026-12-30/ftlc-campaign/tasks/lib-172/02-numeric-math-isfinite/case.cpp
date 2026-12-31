#include <cmath>
#include <cstdio>
int main() {
    volatile double one = 1.0, inf = 1.0 / 0.0, nan = 0.0 / 0.0;
    std::printf("one=%d inf=%d nan=%d\n", (int)(std::isfinite(one) != 0),
                (int)(std::isfinite(inf) != 0), (int)(std::isfinite(nan) != 0));
    return 0;
}
