// std::allocator::construct/destroy (C++11/14, removed in C++20) — used inside
// the allocation-elision feature area; C++14 std::allocator still has them.
#include <cstdio>
#include <memory>
struct Plain { int v; };
int main() {
    std::allocator<Plain> al;
    Plain* r = al.allocate(1);
    al.construct(r, Plain{9});
    int rv = r->v;
    al.destroy(r);
    al.deallocate(r, 1);
    std::printf("rv=%d\n", rv);
    return 0;
}
