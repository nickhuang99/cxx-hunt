#include <cfenv>
#include <cstdio>
int main() {
    std::feraiseexcept(FE_INVALID);
    int before = std::fetestexcept(FE_INVALID) != 0;
    int r = std::feclearexcept(FE_INVALID);
    int after = std::fetestexcept(FE_INVALID) != 0;
    std::printf("rc=%d before=%d after=%d\n", r, before, after);
    return 0;
}
