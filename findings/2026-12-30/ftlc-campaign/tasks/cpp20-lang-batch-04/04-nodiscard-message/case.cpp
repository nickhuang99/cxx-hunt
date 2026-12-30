// P1301R4 [[nodiscard]] with message — attribute argument (string literal) is printed in diagnostics.
#include <cstdio>
[[nodiscard("use the return value!")]] int compute(int x) { return x + 1; }
[[nodiscard]] int plain(int x) { return x; }
struct S {
    [[nodiscard("constructing S has a cost")]] S(int v) : v(v) {}
    [[nodiscard("do not discard result")]] int get() const { return v; }
    int v;
};
int main() {
    compute(1);         // warning expected (with message) but must still compile
    plain(2);           // warning
    S s(3);             // warning
    s.get();            // warning
    printf("%d\n", compute(41));
    return 0;
}
