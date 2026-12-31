#include <memory_resource>
#include <cstdio>
int main() {
    std::pmr::monotonic_buffer_resource buf;
    std::pmr::polymorphic_allocator<int> pa(&buf);
    int* p = pa.allocate(1);
    *p = 9;
    std::printf("v=%d\n", *p);
    return 0;
}
