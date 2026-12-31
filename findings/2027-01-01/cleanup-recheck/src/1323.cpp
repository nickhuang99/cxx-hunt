#include <new>
struct S { int x; constexpr S(int v) : x(v) {} };
constexpr int f() { alignas(S) unsigned char buf[sizeof(S)] = {}; S* p = new (buf) S(7); return p->x; }
static_assert(f() == 7);
int main() { return 0; }
