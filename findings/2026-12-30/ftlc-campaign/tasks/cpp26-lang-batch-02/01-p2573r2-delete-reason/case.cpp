// P2573R2: deleted function definitions with a message (ISO C++26 [dcl.fct.def.delete])
#include <cstdio>
struct Leaks {
    Leaks() = default;
    Leaks(const Leaks&) = delete("Leaks must not be copied; pass by reference");
    Leaks(Leaks&&) = default;
    int f(int) = delete("f(int) was removed in v2; use f(long)");
    int f(long x) { return (int)(x * 2); }
};
int main() {
    Leaks a;
    Leaks b = static_cast<Leaks&&>(a);
    std::printf("%d\n", b.f(21L));
    return 0;
}
