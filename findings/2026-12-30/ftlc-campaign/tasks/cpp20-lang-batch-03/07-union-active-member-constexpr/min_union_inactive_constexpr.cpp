// minimal repro: reading an inactive union member inside a constant expression is not a
// constant expression; C++20 [expr.const]/5.8 (lvalue-to-rvalue conversion applies to an object
// outside its lifetime -> not a constant expression)
union U { int i; unsigned char c; constexpr U() : i(1) {} constexpr ~U() {} };
constexpr int f() { U u; u.c = 65; return u.i; }
int main() { constexpr int x = f(); return x; }
