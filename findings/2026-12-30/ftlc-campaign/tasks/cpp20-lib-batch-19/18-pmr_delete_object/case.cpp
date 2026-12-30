// 18-pmr_delete_object — polymorphic_allocator::delete_object  (P0339R6 / [mem.poly.allocator.mem])
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory_resource>
#include <cstdio>
#include <string>
static int dels = 0, dcalls = 0;
struct D { int* v; ~D() { ++dcalls; } };
int main() {
    alignas(std::string) unsigned char buf[2048];
    std::pmr::monotonic_buffer_resource mr(buf, sizeof buf);
    std::pmr::polymorphic_allocator<std::string> a(&mr);
    std::string* s = a.new_object<std::string>("abc");
    *s += "def";
    std::pmr::polymorphic_allocator<D> ad(&mr);
    D* d = ad.new_object<D>();
    d->v = ad.new_object<int>(3);
    ad.delete_object(d);
    a.delete_object(s);
    std::printf("dcalls=%d del=%d\n", dcalls, dels);
    // delete_object on a plain new_object<int>
    std::pmr::polymorphic_allocator<int> ai(&mr);
    int* p = ai.new_object<int>(1);
    ai.delete_object(p);
    std::printf("ok\n");
}
