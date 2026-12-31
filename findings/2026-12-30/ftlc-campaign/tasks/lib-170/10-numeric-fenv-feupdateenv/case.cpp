#include <cfenv>
#include <cstdio>
int main() {
    std::fenv_t env;
    std::feclearexcept(FE_ALL_EXCEPT);
    std::fegetenv(&env);
    std::feclearexcept(FE_ALL_EXCEPT);
    std::feraiseexcept(FE_INEXACT);
    int r = std::feupdateenv(&env);
    std::printf("rc=%d inexact_kept=%d\n", r, (int)(std::fetestexcept(FE_INEXACT) != 0));
    std::feclearexcept(FE_ALL_EXCEPT);
    return 0;
}
