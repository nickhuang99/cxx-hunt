#include <ratio>
#include <cstdio>
int main() {
    std::printf("g=%d ng=%d\n", (int)std::ratio_greater<std::ratio<1, 2>, std::ratio<1, 3>>::value, (int)std::ratio_greater<std::ratio<1, 3>, std::ratio<1, 2>>::value);
    return 0;
}
