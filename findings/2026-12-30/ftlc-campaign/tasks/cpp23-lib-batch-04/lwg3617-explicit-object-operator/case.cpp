#include <functional>
#include <cstdio>
// LWG3617: deduction guides for explicit object parameter call operators (std::function)
struct S { int v; int operator()(this S& self, int x) { return self.v + x; } };
int main(){ S s{10}; std::function f = s; std::printf("%d\n", f(5)); }
