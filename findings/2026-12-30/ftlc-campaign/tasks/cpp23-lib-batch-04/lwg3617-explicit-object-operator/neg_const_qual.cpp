#include <functional>
#include <cstdio>
struct S { int v; int operator()(this S& self, int x) const { return self.v + x; } };
int main(){ S s{10}; std::function f = S{10}; std::printf("%d %d\n", f(5), s(1)); } // wrong: explicit object fn cannot have cv-qualifier
