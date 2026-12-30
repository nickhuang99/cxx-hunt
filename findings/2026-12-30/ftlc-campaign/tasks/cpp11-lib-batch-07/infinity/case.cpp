// INFINITY (C++11 <cmath>), cppreference numeric/math/INFINITY
#include <cmath>
#include <cstdio>
#include <limits>
#include <cfloat>
int main() {
    // Expands to a constant expression of type float evaluating to positive infinity
    std::printf("isinf=%d pos=%d\n", std::isinf(INFINITY), INFINITY > 0);
    std::printf("float-type=%d\n", (int)sizeof(INFINITY) == (int)sizeof(float));
    // equals numeric_limits<float>::infinity() where infinities are supported
    std::printf("matches-limits=%d\n", INFINITY == std::numeric_limits<float>::infinity());
    // arithmetic behaviour
    float x = INFINITY;
    std::printf("arith=%d %d\n", x + 1.0f == INFINITY, -x == -INFINITY);
    std::printf("sub-inf-nan=%d\n", std::isnan(x - x));
    // comparison: infinite beats every finite value
    std::printf("greater=%d greater-eq=%d\n", (double)x > DBL_MAX, (double)x > (double)FLT_MAX);
    // usable in constant expressions and in comparisons with doubles
    std::printf("double-cmp=%d\n", (double)INFINITY == std::numeric_limits<double>::infinity());
    std::printf("isinf-double=%d\n", std::isinf((double)INFINITY));
    return 0;
}
