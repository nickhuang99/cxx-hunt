// N3664 — Omitting/extending memory allocations (C++14, "Clarifying Memory
// Allocation"): a wording change with no new syntax. The observable program
// exercises new/delete, class-specific operator new/delete, new[]/delete[],
// placement new, std::allocator allocate/deallocate.
#include <cstdio>
#include <cstdlib>
#include <new>
#include <memory>

struct Tracked {
    static int live; static int news; static int dels;
    int v;
    explicit Tracked(int x) : v(x) { ++live; }
    ~Tracked() { --live; }
    void* operator new(std::size_t n) { ++news; void* p = std::malloc(n); if (!p) throw std::bad_alloc(); return p; }
    void operator delete(void* p) noexcept { ++dels; std::free(p); }
};
int Tracked::live = 0; int Tracked::news = 0; int Tracked::dels = 0;

struct Plain { int v; };

int main() {
    Tracked* p = new Tracked(42);
    int v = p->v; delete p;
    Tracked* arr = new Tracked[3]{Tracked(1), Tracked(2), Tracked(3)};
    int s = arr[0].v + arr[2].v; delete[] arr;
    alignas(Plain) unsigned char buf[sizeof(Plain)];
    Plain* q = new (buf) Plain{7};
    int qv = q->v; q->~Plain();
    std::allocator<Plain> al;
    Plain* r = al.allocate(1); int alloc_ok = (r != nullptr); al.deallocate(r, 1);
    std::printf("news=%d dels=%d live=%d v=%d s=%d qv=%d alloc_ok=%d\n",
                Tracked::news, Tracked::dels, Tracked::live, v, s, qv, alloc_ok);
    return 0;
}
