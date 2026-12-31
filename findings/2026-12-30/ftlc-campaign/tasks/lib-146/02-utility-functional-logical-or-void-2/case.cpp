#include <functional>
#include <cstdio>
int main() {
    bool a = true, b = false;
    std::printf("r=%d\n", (int)std::logical_or<void>()(a, b));
    return 0;
}
