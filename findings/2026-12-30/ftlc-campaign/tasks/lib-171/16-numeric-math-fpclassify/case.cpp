#include <cmath>
#include <cstdio>
int main() {
    volatile double z = 0.0, one = 1.0, inf = 1.0 / 0.0, nan = 0.0 / 0.0;
    std::printf("zero=%d normal=%d inf=%d nan=%d\n",
                (int)(std::fpclassify(z) == FP_ZERO), (int)(std::fpclassify(one) == FP_NORMAL),
                (int)(std::fpclassify(inf) == FP_INFINITE), (int)(std::fpclassify(nan) == FP_NAN));
    return 0;
}
