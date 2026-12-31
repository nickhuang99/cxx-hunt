#include <type_traits>
#include <utility>
#include <cstdio>
struct NoSwap { NoSwap(NoSwap&&) = delete; };
int main() {
    std::printf("i=%d ns=%d ni=%d\n",
        (int)std::is_swappable<int>::value,
        (int)std::is_swappable<int&>::value,
        (int)std::is_swappable<NoSwap>::value);
    return 0;
}
