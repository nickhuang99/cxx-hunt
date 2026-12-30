// P2747R2: constexpr placement new (ISO C++26 [expr.const] 2.20.2)
#include <cstdio>
#include <new>
struct S { int x; constexpr S(int v) : x(v) {} };
constexpr int f() { S s(1); S* p = new (&s) S(7); return p->x; }
static_assert(f() == 7);
constexpr int g() { union U { S s; constexpr U() : s(1) {} } u; S* p = new (&u.s) S(9); return p->x; }
static_assert(g() == 9);
int main() { std::printf("%d %d\n", f(), g()); return 0; }
