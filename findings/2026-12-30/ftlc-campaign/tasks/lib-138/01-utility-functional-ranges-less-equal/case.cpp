#include <functional>
#include <cstdio>
int main() {
    std::ranges::less_equal le;
    std::printf("1<=1=%d 2<=1=%d 1<=2=%d\n", (int)le(1, 1), (int)le(2, 1), (int)le(1, 2));
    return 0;
}
