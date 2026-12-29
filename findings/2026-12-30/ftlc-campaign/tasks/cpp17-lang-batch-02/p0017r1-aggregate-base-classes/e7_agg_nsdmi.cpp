#include <cstdio>
struct B { int a = 5; };
struct D : B { int b = 9; int c; };
int main(){ D d{{1}, 2, 3}; D d2{{}, {}, {}}; std::printf("%d,%d,%d %d,%d,%d\n", d.a,d.b,d.c,d2.a,d2.b,d2.c); return 0; }
