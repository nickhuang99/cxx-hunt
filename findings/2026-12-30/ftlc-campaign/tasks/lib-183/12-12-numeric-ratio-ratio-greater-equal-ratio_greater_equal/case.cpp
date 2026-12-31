#include <ratio>
#include <cstdio>
int main() {
    std::printf("ge=%d nge=%d\n", (int)std::ratio_greater_equal<std::ratio<1, 2>, std::ratio<1, 2>>::value, (int)std::ratio_greater_equal<std::ratio<1, 3>, std::ratio<1, 2>>::value);
    return 0;
}
