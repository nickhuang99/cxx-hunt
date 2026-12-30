#include <cstdio>
struct A { static int f(){ static int x = 5; return ++x; } };
int main(){ int a = A::f(); int b = A::f(); printf("%d %d\n", a, b); return 0; }
