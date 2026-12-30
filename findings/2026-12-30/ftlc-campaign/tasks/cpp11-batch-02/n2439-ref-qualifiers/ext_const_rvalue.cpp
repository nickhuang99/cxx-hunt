struct S { int f() const && { return 3; } };
int main(){ return S().f(); }
