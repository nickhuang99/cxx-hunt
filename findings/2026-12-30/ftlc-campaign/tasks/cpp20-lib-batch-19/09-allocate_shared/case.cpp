// 09-allocate_shared — allocate_shared / allocate_shared_for_overwrite  (P1969R0 / P1970R2)
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <cstdio>
#include <cstddef>
#include <memory_resource>
int main() {
    alignas(64) unsigned char buf[2048];
    std::pmr::monotonic_buffer_resource mr(buf, sizeof buf);
    std::pmr::polymorphic_allocator<int> al(&mr);
    auto a = std::allocate_shared<int>(al, 5);
    auto b = std::allocate_shared<int[]>(al, 3);
    b[0]=1; b[2]=3;
    auto c = std::allocate_shared<int>(al, int(7));
    std::printf("a=%d b=%d,%d c=%d use=%d\n", *a, b[0], b[2], *c, (int)a.use_count());
    auto e = std::allocate_shared_for_overwrite<int>(al);
    *e = 9;
    auto f = std::allocate_shared_for_overwrite<int[]>(al, 2);
    f[0] = 4;
    std::printf("ow=%d %d\n", *e, f[0]);
}
