#include <memory>
struct P { int v; };
int main() { std::allocator<P> a; P* p = a.allocate(1); a.construct(p, P{9}); int r = p->v; a.destroy(p); a.deallocate(p, 1); return r; }
