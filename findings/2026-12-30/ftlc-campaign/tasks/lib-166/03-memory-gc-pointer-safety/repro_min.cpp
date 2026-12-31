#include <memory>
#include <cstdio>
int main() {
    std::pointer_safety a = std::pointer_safety::relaxed;
    std::pointer_safety b = std::pointer_safety::strict;
    std::printf("diff=%d pref=%d\n", (int)(a != b), (int)std::pointer_safety::preferred != 0);
    return 0;
}
