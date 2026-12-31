#include <ratio>
#include <cstdio>
int main() {
    using R = std::ratio<2, 4>;          // reduces to 1/2
    using S = std::ratio_add<R, std::ratio<1, 2>>;
    std::printf("%ld/%ld add=%ld/%ld\n", (long)R::num, (long)R::den, (long)S::num, (long)S::den);
    std::printf("eq=%d\n", (int)std::ratio_equal<R, std::ratio<1, 2>>::value);
    return 0;
}
