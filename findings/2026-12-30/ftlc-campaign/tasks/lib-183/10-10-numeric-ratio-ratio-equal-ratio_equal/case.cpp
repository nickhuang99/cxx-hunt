#include <ratio>
#include <cstdio>
int main() {
    std::printf("eq=%d ne=%d\n", (int)std::ratio_equal<std::ratio<1, 2>, std::ratio<2, 4>>::value, (int)std::ratio_equal<std::ratio<1, 2>, std::ratio<1, 3>>::value);
    return 0;
}
