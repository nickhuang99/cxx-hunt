#include <memory_resource>
#include <cstdio>
int main() {
    std::pmr::monotonic_buffer_resource r;
    std::pmr::polymorphic_allocator<int> a(&r);
    int* p = a.allocate(4);
    printf("%d\n", (int)(p != 0));
    return 0;
}
