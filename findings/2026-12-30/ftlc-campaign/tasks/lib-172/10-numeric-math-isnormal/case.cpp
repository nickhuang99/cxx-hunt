#include <cmath>
#include <cstdio>
int main() {
    volatile double one = 1.0, z = 0.0, inf = 1.0 / 0.0;
    std::printf("one=%d zero=%d inf=%d\n", (int)(std::isnormal(one) != 0),
                (int)(std::isnormal(z) != 0), (int)(std::isnormal(inf) != 0));
    return 0;
}
