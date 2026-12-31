#include <ratio>
#include <cstdio>
int main() {
    std::printf("le=%d nle=%d\n", (int)std::ratio_less_equal<std::ratio<1, 2>, std::ratio<1, 2>>::value, (int)std::ratio_less_equal<std::ratio<1, 2>, std::ratio<1, 3>>::value);
    return 0;
}
