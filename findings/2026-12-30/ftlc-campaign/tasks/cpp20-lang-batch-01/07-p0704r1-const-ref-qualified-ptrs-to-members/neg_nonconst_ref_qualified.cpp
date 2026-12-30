// a pointer to a &&-qualified member can be formed; calling it on an lvalue is ill-formed at call site
struct S { int f() && { return 1; } };
int main() { S s; int (S::*p)() && = &S::f; return (s.*p)(); }
