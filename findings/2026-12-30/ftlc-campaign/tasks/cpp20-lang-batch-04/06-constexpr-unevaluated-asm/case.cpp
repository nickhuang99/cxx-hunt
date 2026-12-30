// P1668R1 Unevaluated asm-declaration in constexpr functions
// An asm-declaration reached at run time inside a constexpr function is allowed as long as
// the constant-evaluation path does not evaluate it (ISO C++20 [expr.const] / P1668R1;
// cppreference language/constexpr — __cpp_constexpr 201907L "Trivial default initialization
// and asm-declaration in constexpr functions").
#include <cstdio>
constexpr int f(int x) {
    if (x < 0) {          // never taken in a constant expression
        asm("nop");       // asm-declaration in a constexpr function: P1668R1
        return 0;
    }
    return x + 1;
}
static_assert(f(1) == 2, "");
int main() {
    printf("%d\n", f(5) - 6);
    return 0;
}
