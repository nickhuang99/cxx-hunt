#include <ratio>
#include <cstdio>
int main() {
    std::printf("ne=%d nne=%d\n", (int)std::ratio_not_equal<std::ratio<1, 2>, std::ratio<1, 3>>::value, (int)std::ratio_not_equal<std::ratio<1, 2>, std::ratio<2, 4>>::value);
    return 0;
}
