#include <cstdio>
struct B { int x; B(int a, int b = 10) : x(a+b) {} };
struct D : B { using B::B; int y = 1; };
struct E : D { using D::D; };
int main(){ D d(1); E e(2); std::printf("%d %d %d %d\n", d.x, d.y, e.x, e.y); return 0; }
