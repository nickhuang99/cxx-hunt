// 14-pmr_allocate_bytes — polymorphic_allocator::allocate_bytes  (P0426R1? P0339R6 / [mem.poly.allocator.mem])
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory_resource>
#include <cstdio>
#include <cstdint>
#include <cstddef>
int main() {
    alignas(64) unsigned char buf[512];
    std::pmr::monotonic_buffer_resource mr(buf, sizeof buf);
    std::pmr::polymorphic_allocator<int> a(&mr);
    void* p = a.allocate_bytes(32, 16);
    void* q = a.allocate_bytes(sizeof(int)*4);
    std::printf("p=%d q=%d diff=%d al16=%d\n", (int)(p != nullptr), (int)(q != nullptr), (int)((char*)q-(char*)p), (int)((reinterpret_cast<std::uintptr_t>(p) % 16) == 0));
    static_assert(std::is_same_v<decltype(a.allocate_bytes(1)), void*>);
    // allocation_result-like: bytes requested via memory_resource
    std::pmr::memory_resource* r = a.resource();
    std::printf("res=%d\n", (int)(r == &mr));
}
