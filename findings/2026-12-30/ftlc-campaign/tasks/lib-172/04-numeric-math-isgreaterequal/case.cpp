#include <cmath>
#include <cstdio>
int main() {
    volatile double one = 1.0, two = 2.0;
    volatile double nan = 0.0 / 0.0;
    std::printf("isgreaterequal_eq=%d nan=%d eq2=%d\\n", (int)(std::isgreaterequal(one, one) != 0),
                (int)(std::isgreaterequal(nan, one) != 0), (int)(std::isgreaterequal(two, two) != 0));
    return 0;
}
