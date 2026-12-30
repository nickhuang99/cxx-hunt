#include <cstdio>
struct B { int a,b; B(int x, int y=5):a(x),b(y){} };
struct D : B { using B::B; };
int main(){ D d(1); printf("%d %d\n", d.a, d.b); return 0; }
