// P1771R1 [[nodiscard]] for constructors — constructs a value that is discarded may warn.
#include <cstdio>
struct T {
    [[nodiscard]] T(int) {}
};
struct U {
    [[nodiscard("U(int) must be used")]] U(int) {}
};
T make() { return T(1); }         // OK: value returned (not discarded)
int main() {
    T(1);                          // warning: discarded nodiscard constructor result
    U(2);                          // warning with message
    T t = make();
    (void)t;
    puts("ok");
    return 0;
}
