#include <cstddef>
#include <cstdio>
int main() {
    std::byte a{7}, b{2};
    std::byte x = a & b;
    std::printf("and=%d or=%d\n", (int)std::to_integer<int>(x), (int)std::to_integer<int>(a | b));
    return 0;
}
