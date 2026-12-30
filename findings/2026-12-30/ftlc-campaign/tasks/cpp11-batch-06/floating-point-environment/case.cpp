// Floating-point environment (C++11 <cfenv>, [cfenv])
// Typical use: save/restore dialect state, test exception flags, rounding modes.
#include <cfenv>
#include <cmath>
#include <cstdio>
#pragma STDC FENV_ACCESS ON
int main() {
    std::fenv_t saved;
    if (std::fegetenv(&saved) != 0) { std::printf("fegetenv-fail\n"); return 2; }
    int r = std::fegetround();
    std::printf("round-default-ok=%d\n", r == FE_TONEAREST);
    // rounding mode switch + check
    if (std::fesetround(FE_DOWNWARD) == 0) {
        std::printf("setround-ok=%d\n", std::fegetround() == FE_DOWNWARD);
        std::fesetround(FE_TONEAREST);
    } else { std::printf("setround-ok=0\n"); }
    // raise + test + clear
    if (std::fetestexcept(FE_ALL_EXCEPT) == 0) {
        if (std::feraiseexcept(FE_DIVBYZERO) == 0) {
            std::printf("flag-raised=%d\n", (std::fetestexcept(FE_DIVBYZERO) != 0));
            std::feclearexcept(FE_DIVBYZERO);
            std::printf("flag-cleared=%d\n", std::fetestexcept(FE_DIVBYZERO) == 0);
        } else { std::printf("flag-raised=0\n"); }
    }
    // divide by zero really raises FE_DIVBYZERO (volatile keeps the op)
    std::feclearexcept(FE_ALL_EXCEPT);
    volatile double z = 0.0, one = 1.0;
    volatile double q = one / z;
    std::printf("divzero-flag=%d nonzero=%d\n", (std::fetestexcept(FE_DIVBYZERO) != 0), q != 0.0);
    std::feclearexcept(FE_ALL_EXCEPT);
    // save/restore: leave the default env
    std::fesetenv(&saved);
    std::fesetenv(FE_DFL_ENV);
    std::printf("restored-round-ok=%d\n", std::fegetround() == r);
    return 0;
}
