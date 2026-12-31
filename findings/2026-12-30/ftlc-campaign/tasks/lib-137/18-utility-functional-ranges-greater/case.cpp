#include <functional>
#include <cstdio>
int main() {
    std::ranges::greater gt;
    std::printf("3>2=%d 2>3=%d 2>2=%d\n", (int)gt(3, 2), (int)gt(2, 3), (int)gt(2, 2));
    return 0;
}
