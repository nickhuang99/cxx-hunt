#include <cfenv>
#include <cstdio>
int main() {
    std::fenv_t env;
    std::feclearexcept(FE_ALL_EXCEPT);
    std::feraiseexcept(FE_INEXACT);
    int r = std::feholdexcept(&env);
    int cleared = std::fetestexcept(FE_ALL_EXCEPT) == 0;
    std::fesetenv(&env);
    std::printf("rc=%d cleared=%d restored=%d\n", r, cleared,
                (int)(std::fetestexcept(FE_INEXACT) != 0));
    std::feclearexcept(FE_ALL_EXCEPT);
    return 0;
}
