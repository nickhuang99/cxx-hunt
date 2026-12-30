// P0401R6 Providing size feedback in the Allocator interface
#include <memory>
#include <cstdio>
#include <type_traits>
int main() {
    std::allocator<int> a;
    auto r = a.allocate_at_least(std::size_t(10));
    std::printf("%d %d %d\n", r.count >= 10, (int)std::is_same_v<decltype(r), std::allocation_result<int*>>,
                r.ptr != nullptr);
    a.deallocate(r.ptr, r.count);
    auto r2 = std::allocator_traits<std::allocator<int>>::allocate_at_least(a, 3);
    std::printf("%d\n", r2.count >= 3);
    a.deallocate(r2.ptr, r2.count);
}
