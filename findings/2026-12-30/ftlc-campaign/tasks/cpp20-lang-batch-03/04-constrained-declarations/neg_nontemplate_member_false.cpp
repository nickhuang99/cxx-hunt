// constrained non-template member whose constraint is false but declared: call ill-formed
struct S { void f() requires (sizeof(int) == 99) { } };
int main() { S s; s.f(); return 0; }
