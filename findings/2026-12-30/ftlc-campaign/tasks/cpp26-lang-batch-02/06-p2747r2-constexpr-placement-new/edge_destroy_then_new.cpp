// destroy the object, then placement-new into the same storage inside a constant expression:
// storage duration did NOT begin within E -> ill-formed (gcc/clang reject)
#include <new>
struct S { int x; constexpr S(int v) : x(v) {} };
constexpr int f() { S s(1); s.~S(); S* p = new (&s) S(7); return p->x; }
static_assert(f() == 7);
int main() { return 0; }
