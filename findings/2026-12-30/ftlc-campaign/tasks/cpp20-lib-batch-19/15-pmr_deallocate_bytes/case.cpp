// 15-pmr_deallocate_bytes — polymorphic_allocator::deallocate_bytes  (P0339R6 / [mem.poly.allocator.mem])
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory_resource>
#include <cstdio>
#include <cstddef>
static int dels = 0;
struct Counting : std::pmr::memory_resource {
    char pool[1024]; std::size_t off = 0;
    void* do_allocate(std::size_t b, std::size_t al) override { std::size_t a = (off + al - 1) / al * al; off = a + b; return pool + a; }
    void do_deallocate(void* p, std::size_t b, std::size_t al) override { ++dels; std::printf("dealloc(bytes=%zu,al=%zu) ", b, al); }
    bool do_is_equal(const memory_resource& o) const noexcept override { return this == &o; }
};
int main() {
    Counting m;
    std::pmr::polymorphic_allocator<int> a(&m);
    void* p = a.allocate_bytes(24, 8);
    void* q = a.allocate_bytes(16);
    a.deallocate_bytes(p, 24, 8);
    a.deallocate_bytes(q, 16);
    std::printf("dels=%d\n", dels);
    static_assert(!noexcept(a.deallocate_bytes(p, 24, 8)));
}
