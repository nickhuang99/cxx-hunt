#include <cstdio>
#include <utility>
// P2169R4: a block variable / non-static member / structured binding / lambda capture named '_'
// may be redeclared in the same scope; using such a redeclared '_' is ill-formed.
struct S { int _; };  // one member named _
struct M { int _; int _; };  // name-independent non-static members may repeat (never accessed)
int main() {
    auto _ = 42;
    auto _ = 0;                         // redeclaration of a placeholder variable: OK
    auto [_, _] = std::pair{1, 2};      // structured bindings named '_'
    printf("%d %lu\n", S{1}._, sizeof(M));
    return 0;
}
