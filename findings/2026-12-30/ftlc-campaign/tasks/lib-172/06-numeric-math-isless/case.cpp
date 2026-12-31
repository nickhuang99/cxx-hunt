#include <cmath>
#include <cstdio>
int main() {
    volatile double one = 1.0, two = 2.0;
    volatile double nan = 0.0 / 0.0;
    std::printf("isless_eq=%d nan=%d eq2=%d\\n", (int)(std::isless(one, one) != 0),
                (int)(std::isless(nan, one) != 0), (int)(std::isless(two, two) != 0));
    return 0;
}
