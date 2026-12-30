#include <new>
struct S { int x; constexpr S(int v) : x(v) {} };
constexpr int f() { S s(1); S* p = new (&s) S(7); p->~S(); return 1; }
static_assert(f() == 1);
int main() { return 0; }
