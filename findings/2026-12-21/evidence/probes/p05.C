// explicit object parameter (deducing this) C++23
struct S { int f(this S& self) { return 1; } };
int main(){ S s; return s.f(); }
