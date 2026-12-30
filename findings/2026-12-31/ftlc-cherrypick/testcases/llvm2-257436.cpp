#include <stdio.h>
typedef union { long l; double d; } U __attribute__((transparent_union));
__attribute__((noinline)) void f(U u) { printf("%g\n", u.d); }
int main(void) { double x = 2.5; f(x); return 0; }
