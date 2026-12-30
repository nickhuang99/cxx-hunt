// constrained non-template member with unsatisfied constraint: call is ill-formed
struct S { void f() requires false {} };
int main() { S s; s.f(); return 0; }
