#include <cstddef>
#include <cstdio>
int main() {
    std::byte b = std::byte{0x7f};
    std::printf("val=%d shift=%d\n", (int)b, (int)(b << 1));
    return 0;
}
