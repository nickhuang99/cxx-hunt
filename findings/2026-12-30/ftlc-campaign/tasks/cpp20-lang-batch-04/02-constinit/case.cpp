// P1143R2 constinit — variable must be constant-initialized; static init order safety.
#include <cstdio>
constexpr int f(int n) { return n * 2; }
constinit int a = f(21);        // constant-initialized, dynamic-init check
constinit int b = 0;            // zero-init
struct S { int x; constexpr S(int v) : x(v) {} };
constinit S s{7};
extern constinit int ext;       // constinit is a declaration-only specifier
constinit int ext = 9;
int counter = f(1);             // dynamic init
// constinit with a non-constant initializer must be rejected:
// constinit int bad = counter;
// constinit thread_local int tl = 3;  // constinit on thread_local
int main() {
#if __cpp_constinit >= 201907L
    printf("ftm=%ld a=%d b=%d s=%d ext=%d\n", (long)__cpp_constinit, a, b, s.x, ext);
#else
    puts("ftm missing");
#endif
    return 0;
}
