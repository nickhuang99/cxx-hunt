#include <cstddef>
#include <cstdio>
int main() {
    std::byte b{0x0F};
    std::byte c = b | std::byte(0x30);
    std::printf("c=%d shift=%d\n", (int)std::to_integer<int>(c), (int)std::to_integer<int>(c << 1));
    return 0;
}
