#include <future>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    std::printf("default=%d alloc=%d\n",
        (int)std::uses_allocator<std::packaged_task<int()>, std::allocator<int>>::value,
        (int)std::uses_allocator<std::packaged_task<int()>, std::allocator<void>>::value);
    return 0;
}
