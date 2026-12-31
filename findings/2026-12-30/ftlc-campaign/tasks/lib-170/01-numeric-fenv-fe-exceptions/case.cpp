#include <cfenv>
#include <cstdio>
int main() {
    std::feclearexcept(FE_ALL_EXCEPT);
    std::feraiseexcept(FE_DIVBYZERO | FE_INEXACT);
    int mask = std::fetestexcept(FE_ALL_EXCEPT);
    int got = (mask & FE_DIVBYZERO) != 0 && (mask & FE_INEXACT) != 0 && (mask & FE_INVALID) == 0;
    std::printf("got=%d clear=%d\n", got, (int)(FE_ALL_EXCEPT != 0));
    std::feclearexcept(FE_ALL_EXCEPT);
    return 0;
}
