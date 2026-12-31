#include <cmath>
#include <cstdio>
int main() {
    volatile double inf = 1.0 / 0.0, one = 1.0, nan = 0.0 / 0.0;
    std::printf("inf=%d one=%d nan=%d\n", (int)(std::isinf(inf) != 0),
                (int)(std::isinf(one) != 0), (int)(std::isinf(nan) != 0));
    return 0;
}
