#include <cstdio>
#include <utility>
// P1091R3/P1381R1 structured bindings: lambda capture and storage-class specifiers (mutable/static)
struct P { int x; int y; };
int main() {
    auto [a, b] = P{3, 4};
    auto lam = [a, b] { return a * 10 + b; };
    auto lam2 = [a, b]() mutable { a += 100; return a + b; };
    static auto [s1, s2] = P{7, 8};   // P1381R1? static on structured binding (static is allowed on structured binding in block scope)
    auto lam3 = [&a] { return a + 1; };
    std::printf("%d %d %d %d\n", lam(), lam2(), lam3(), s1 + s2);
    return 0;
}
