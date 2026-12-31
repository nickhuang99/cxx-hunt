#include <functional>
#include <cstdio>
int main() {
    std::ranges::greater_equal ge;
    std::printf("3>=3=%d 2>=3=%d 4>=3=%d\n", (int)ge(3, 3), (int)ge(2, 3), (int)ge(4, 3));
    return 0;
}
