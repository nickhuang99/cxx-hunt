#include <functional>
#include <cstdio>
// P1169R4: deduction guides update for static operator()
struct S { static int operator()(int x){ return x+1; } };
struct D { int operator()(int x) const { return x+2; } };
int main(){ std::function f = S{}; std::function g = D{}; std::printf("%d %d\n", f(1), g(1)); }
