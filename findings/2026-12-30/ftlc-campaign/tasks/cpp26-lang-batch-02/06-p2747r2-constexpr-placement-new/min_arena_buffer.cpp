// placement new into a raw unsigned char buffer inside a constant expression:
// [expr.const]/2.20.2.1 requires the placement argument to point to an object
// transparently replaceable by the created object -> ill-formed (gcc/clang reject)
#include <new>
struct S { int x; constexpr S(int v) : x(v) {} };
constexpr int f() { alignas(S) unsigned char buf[sizeof(S)] = {}; S* p = new (buf) S(7); return p->x; }
static_assert(f() == 7);
int main() { return 0; }
