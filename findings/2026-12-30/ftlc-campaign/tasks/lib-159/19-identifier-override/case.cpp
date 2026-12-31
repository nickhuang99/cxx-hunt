#include <cstdio>
struct B { virtual int f() { return 1; } };
struct D : B { int f() override { return 3; } };
int main(){ B* b = new D; std::printf("%d\n", b->f()); }
