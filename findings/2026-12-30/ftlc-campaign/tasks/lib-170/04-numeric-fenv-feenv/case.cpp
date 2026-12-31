#include <cfenv>
#include <cstdio>
int main() {
    std::fenv_t env;
    std::feclearexcept(FE_ALL_EXCEPT);
    std::feraiseexcept(FE_INEXACT);
    int g = std::fegetenv(&env);
    std::feclearexcept(FE_ALL_EXCEPT);
    int s = std::fesetenv(&env);
    std::printf("get=%d set=%d restored=%d\n", g, s, (int)(std::fetestexcept(FE_INEXACT) != 0));
    std::feclearexcept(FE_ALL_EXCEPT);
    return 0;
}
