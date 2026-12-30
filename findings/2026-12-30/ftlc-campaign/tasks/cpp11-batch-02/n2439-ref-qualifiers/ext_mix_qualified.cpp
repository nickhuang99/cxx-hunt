struct S { int f() { return 1; } int f() & { return 2; } };
int main(){ S s; return s.f(); }
