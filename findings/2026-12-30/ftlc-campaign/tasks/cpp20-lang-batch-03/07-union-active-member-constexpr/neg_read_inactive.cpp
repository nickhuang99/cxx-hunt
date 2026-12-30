// reading an inactive union member during constant evaluation is not a constant expression
union U { int i; unsigned char c; constexpr U() : i(1) {} constexpr ~U() {} };
constexpr int f() { U u; u.c = 65; return u.i; }
int main() { constexpr int x = f(); return x; }
