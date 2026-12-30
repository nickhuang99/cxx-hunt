struct S { int f() & { return 1; } };
int main(){ return S().f(); }
