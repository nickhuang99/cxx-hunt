// 02-nsdmi — EDGE: NSDMI in a union must be on at most one member ([class.union]/1),
// a negative case; and an NSDMI that is not a constant expression is still valid
// for a non-aggregate class.
#include <cstdio>
struct U {
    int a = 1;
    int b;
};
struct Dyn {
    int n = (std::printf("nsdmi-runs\n"), 42);   // non-constexpr NSDMI
};
int main() {
    Dyn d;
    std::printf("dyn %d\n", d.n);
    return 0;
}
