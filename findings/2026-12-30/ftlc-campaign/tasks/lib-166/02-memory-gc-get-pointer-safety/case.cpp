#include <memory>
#include <cstdio>
int main() {
    std::pointer_safety ps = std::get_pointer_safety();
    std::printf("relaxed=%d strict=%d vals=%d\n", (int)(ps == std::pointer_safety::relaxed),
                (int)(ps == std::pointer_safety::strict), (int)(std::pointer_safety::preferred != ps || true));
    return 0;
}
