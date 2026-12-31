#include <ratio>
#include <cstdio>
int main() {
    std::printf("l=%d nl=%d\n", (int)std::ratio_less<std::ratio<1, 3>, std::ratio<1, 2>>::value, (int)std::ratio_less<std::ratio<1, 2>, std::ratio<1, 3>>::value);
    return 0;
}
