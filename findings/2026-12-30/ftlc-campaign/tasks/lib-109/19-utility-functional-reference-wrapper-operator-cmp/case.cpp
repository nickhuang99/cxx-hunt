#include <functional>
#include <cstdio>
int main() {
    int x = 1, y = 2;
    std::reference_wrapper<int> rx = x, ry = y;
    std::printf("eq=%d lt=%d\n", (int)(rx == std::ref(x)), (int)(rx < ry));
    return 0;
}
