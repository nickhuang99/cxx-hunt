#include <cfenv>
#include <cstdio>
int main() {
    std::feclearexcept(FE_ALL_EXCEPT);
    std::feraiseexcept(FE_OVERFLOW);
    std::fexcept_t fl;
    int g = std::fegetexceptflag(&fl, FE_OVERFLOW);
    std::feclearexcept(FE_OVERFLOW);
    int s = std::fesetexceptflag(&fl, FE_OVERFLOW);
    std::printf("get=%d set=%d restored=%d\n", g, s, (int)(std::fetestexcept(FE_OVERFLOW) != 0));
    std::feclearexcept(FE_ALL_EXCEPT);
    return 0;
}
