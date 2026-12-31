#include <functional>
#include <cstdio>
int main() {
    std::ranges::less lt;
    std::printf("1<2=%d 2<2=%d\n", (int)lt(1, 2), (int)lt(2, 2));
    return 0;
}
