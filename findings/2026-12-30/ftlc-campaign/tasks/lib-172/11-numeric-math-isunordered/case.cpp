#include <cmath>
#include <cstdio>
int main() {
    volatile double one = 1.0, nan = 0.0 / 0.0;
    std::printf("nn=%d nan=%d\n", (int)(std::isunordered(one, one) != 0),
                (int)(std::isunordered(nan, one) != 0));
    return 0;
}
