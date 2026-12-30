#include <functional>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    std::printf("uses_fn=%d uses_int=%d\n", (int)std::uses_allocator<std::function<int()>, std::allocator<int>>::value, (int)std::uses_allocator<int, std::allocator<int>>::value);
    return 0;
}
