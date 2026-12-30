// P1152R4 Deprecating some uses of volatile — [[deprecated]]-style diagnostics on
// compound assignment and ++/-- on volatile, volatile-qualified params/return/structured-binding.
// C++20: these uses remain valid (deprecated, not removed until C++26).
#include <cstdio>
volatile int v = 0;
void f(volatile int param) { (void)param; }
volatile int g() { return 1; }
struct S { int a, b; };
int main() {
    int x = 0;
    v = x;           // ok: plain assignment still allowed
    v += 1;          // deprecated in C++20
    v++;             // deprecated in C++20
    v--;             // deprecated in C++20
    x = 1;
    int arr[2] = {1, 2};
    auto [va, vb] = S{3, 4}; // structured binding: volatile qualifier on the hidden var
    volatile int vv = 2;
    auto [a2, b2] = S{vv, 5};
    printf("%d %d %d %d\n", (int)v, x, va + vb, a2 + b2);
    return 0;
}
