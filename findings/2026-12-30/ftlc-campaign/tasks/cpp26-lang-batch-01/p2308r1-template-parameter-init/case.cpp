#include <cstdio>
// P2308R1 (DR): template arguments are template-parameter-initialized; a braced-init-list
// is allowed for a non-type template parameter (list-initialization).
struct P { constexpr P(int a, int b) : x(a), y(b) {} int x, y; };
template<P p> struct S { static constexpr int v = p.y; };
static_assert(S<P{1, 2}>::v == 2);
int main() {
    printf("%d\n", S<P{1, 2}>::v);
    return S<P{1, 2}>::v - 2;
}
