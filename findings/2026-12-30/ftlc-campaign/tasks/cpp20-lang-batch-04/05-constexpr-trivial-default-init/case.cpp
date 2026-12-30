// P1331R2 Trivial default initialization in constexpr functions
// P1331 (CWG2839) allows uninitialized objects in constexpr functions when they are
// default-initialized trivially and only written before read.
#include <cstdio>
constexpr int f() {
    int a;          // trivial default init: allowed in constexpr since P1331
    a = 5;
    return a * 2;
}
constexpr int g() {
    int a;          // reading an indeterminate value is still not a constant expression
    return a;
}
// constexpr int bad = g();   // must be rejected
static_assert(f() == 10, "");
int main() {
    printf("%d\n", f());
    // constexpr int local = f(); printf("%d\n", local);
    return 0;
}
