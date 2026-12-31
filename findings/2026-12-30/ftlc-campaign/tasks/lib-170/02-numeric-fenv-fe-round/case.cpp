#include <cfenv>
#include <cstdio>
int main() {
    int orig = std::fegetround();
    int ok1 = std::fesetround(FE_UPWARD) == 0 && std::fegetround() == FE_UPWARD;
    int ok2 = std::fesetround(FE_DOWNWARD) == 0 && std::fegetround() == FE_DOWNWARD;
    std::fesetround(FE_TONEAREST);
    std::printf("up=%d down=%d default_nearest=%d\n", ok1, ok2, (int)(orig == FE_TONEAREST));
    return 0;
}
