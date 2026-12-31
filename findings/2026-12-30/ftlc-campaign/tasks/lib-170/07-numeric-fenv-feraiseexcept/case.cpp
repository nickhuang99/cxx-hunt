#include <cfenv>
#include <cstdio>
int main() {
    std::feclearexcept(FE_ALL_EXCEPT);
    int r = std::feraiseexcept(FE_DIVBYZERO | FE_INVALID);
    int mask = std::fetestexcept(FE_DIVBYZERO | FE_INVALID);
    std::printf("rc=%d both=%d\n", r, (int)(mask == (FE_DIVBYZERO | FE_INVALID)));
    std::feclearexcept(FE_ALL_EXCEPT);
    return 0;
}
