// 16-pmr_allocate_object — polymorphic_allocator::allocate_object  (P0339R6 / [mem.poly.allocator.mem])
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory_resource>
#include <cstdio>
#include <type_traits>
struct Big { int x[3]; double d; };
int main() {
    alignas(Big) unsigned char buf[1024];
    std::pmr::monotonic_buffer_resource mr(buf, sizeof buf);
    std::pmr::polymorphic_allocator<Big> a(&mr);
    Big* p = a.allocate_object<Big>(2);
    p[0].x[0] = 1; p[1].x[2] = 7;
    int* ip = a.allocate_object<int>(3);
    ip[0] = 5;
    std::printf("p=%d x=%d,%d ip=%d\n", (int)(p != nullptr), p[0].x[0], p[1].x[2], ip[0]);
    std::printf("types=%d,%d\n", (int)std::is_same_v<decltype(p), Big*>, (int)std::is_same_v<decltype(ip), int*>);
    std::printf("aligned=%d,%d\n", (int)((reinterpret_cast<std::uintptr_t>(p) % alignof(Big)) == 0), (int)((reinterpret_cast<std::uintptr_t>(ip) % alignof(int)) == 0));
}
