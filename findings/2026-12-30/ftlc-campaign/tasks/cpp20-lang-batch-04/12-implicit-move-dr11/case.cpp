// P1825R0 DR11: Implicit move for more local objects and rvalue references
// Treats implicitly movable entities (local vars, by-value params, rvalue ref params) as rvalues
// when used as the operand of return / throw / co_return.
#include <cstdio>
#include <utility>
#include <memory>
static int moved_from = 0;
struct T {
    int v;
    T(int x) : v(x) {}
    T(const T& o) : v(o.v) { puts("copy"); }
    T(T&& o) noexcept : v(o.v) { o.v = -1; moved_from++; puts("move"); }
};
T by_value(T t) { return t; }            // by-value param → implicit move on return
T by_rvalueref(T&& t) { return t; }      // rvalue reference param → implicit move
T local() { T t(5); return t; }          // local var → implicit move
struct M { std::unique_ptr<int> p; M(std::unique_ptr<int> q) : p(std::move(q)) {} };
M mfn(std::unique_ptr<int> q) { return M(std::move(q)); }
int main() {
    T a(1);
    T b = local();
    T c = by_value(a);
    printf("%d %d %d moved=%d\n", b.v, c.v, a.v, moved_from);
    return 0;
}
