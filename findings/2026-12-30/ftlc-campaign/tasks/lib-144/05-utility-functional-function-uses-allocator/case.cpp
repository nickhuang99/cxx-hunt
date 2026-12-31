#include <functional>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    std::printf("alloc=%d allocvoid=%d\n",
        (int)std::uses_allocator<std::function<void()>, std::allocator<int>>::value,
        (int)std::uses_allocator<std::function<void()>, std::allocator<void>>::value);
    return 0;
}
