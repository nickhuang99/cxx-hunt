// minimal repro: taking the address of an immediate (consteval) function is ill-formed
// ISO C++20 [expr.prim.id]/3.4 (an id-expression naming an immediate function is only allowed
// as part of a call to it that produces a constant expression) / [dcl.constexpr]
consteval int sq(int x) { return x * x; }
int main() { auto p = &sq; (void)p; return 0; }
