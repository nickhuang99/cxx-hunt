#include <cstdio>
thread_local int a = 3;
static thread_local int b = a + 4;
int main(){ printf("%d %d\n", a, b); return 0; }
