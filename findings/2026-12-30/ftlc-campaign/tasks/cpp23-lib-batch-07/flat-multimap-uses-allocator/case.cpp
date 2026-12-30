// std::uses_allocator<std::flat_multimap<...>, Allocator> (P0429R9)
// Standard: uses_allocator_v<KeyContainer, Alloc> && uses_allocator_v<MappedContainer, Alloc>
#include <flat_map>
#include <memory>
#include <cstdio>
int main() {
    using T = std::flat_multimap<int, int>;
    using A = std::allocator<int>;
    std::printf("with_alloc=%d without=%d\n",
                (int)std::uses_allocator<T, A>::value,
                (int)std::uses_allocator<T, int>::value);
    // Default adaptor containers are std::vector<int> -> uses_allocator<vector<int>, allocator<int>> == true
    std::printf("vector_ref=%d\n", (int)std::uses_allocator<std::vector<int>, A>::value);
    return 0;
}
