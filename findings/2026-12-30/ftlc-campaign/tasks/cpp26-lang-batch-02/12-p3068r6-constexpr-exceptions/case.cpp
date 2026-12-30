// P3068R6: constexpr exceptions (ISO C++26 [dcl.constexpr] / [expr.const])
#include <cstdio>
constexpr int f(int x) { try { if (x) throw x; } catch (int e) { return e + 1; } return 0; }
int main() { std::printf("%d %d\n", f(5), f(0)); return 0; }
