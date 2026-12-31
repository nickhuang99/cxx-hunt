#include <cfenv>
#include <cstdio>
int main() {
    std::feclearexcept(FE_ALL_EXCEPT);
    std::feraiseexcept(FE_UNDERFLOW);
    int m = std::fetestexcept(FE_ALL_EXCEPT);
    std::printf("underflow_only=%d none=%d\n", (int)(m == FE_UNDERFLOW), (int)(m & FE_OVERFLOW));
    std::feclearexcept(FE_ALL_EXCEPT);
    return 0;
}
