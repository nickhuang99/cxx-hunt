#include <cfenv>
#include <cstdio>
int main() {
    int orig = std::fegetround();
    std::fesetround(FE_TOWARDZERO);
    int now = std::fegetround();
    std::fesetround(orig);
    std::printf("towardzero=%d restored=%d\n", (int)(now == FE_TOWARDZERO),
                (int)(std::fegetround() == orig));
    return 0;
}
