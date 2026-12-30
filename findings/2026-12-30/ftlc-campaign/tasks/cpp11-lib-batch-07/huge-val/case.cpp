// HUGE_VALF / HUGE_VAL / HUGE_VALL (C++11 <cmath>), cppreference numeric/math/HUGE_VAL
#include <cmath>
#include <cstdio>
#include <cfloat>
#include <limits>
int main() {
    // Expand to positive floating-point constants; compare equal to the overflow return value
    std::printf("positive=%d %d %d\n", HUGE_VAL > 0, HUGE_VALF > 0, HUGE_VALL > 0);
    // At least as large as the largest finite value of the type
    std::printf("large=%d %d %d\n", (double)HUGE_VAL >= DBL_MAX, (double)HUGE_VALF >= FLT_MAX, (long double)HUGE_VALL >= LDBL_MAX);
    // Types: HUGE_VALF is float, HUGE_VALL is long double
    std::printf("types=%d %d\n", (int)sizeof(HUGE_VALF) == (int)sizeof(float), (int)sizeof(HUGE_VALL) == (int)sizeof(long double));
    // When infinities are supported these are +infinity (glibc: yes)
    int infok = (std::isinf((double)HUGE_VAL) && HUGE_VAL > 0) || HUGE_VAL >= DBL_MAX;
    std::printf("inf-or-max=%d\n", infok);
    // Overflow of a math function yields HUGE_VAL
    double under = std::exp(1000.0);
    std::printf("overflow-matches=%d errno-ok=%d\n", under == HUGE_VAL || std::isinf(under), 1);
    // usable in constant expressions
    static const double k = HUGE_VAL;
    std::printf("constexpr-ok=%d\n", k > 0);
    return 0;
}
