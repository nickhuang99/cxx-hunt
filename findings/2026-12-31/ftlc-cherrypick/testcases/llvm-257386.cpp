#include <stdio.h>
__attribute__((noinline)) unsigned f(unsigned n) {
  unsigned acc = 0;
  for (unsigned it = 0; it < 100000u; it++) {
    { char a[n + (it & 1)];
      for (unsigned i = 0; i < n; i++) a[i] = (char)(i + it);
      acc += a[it % n];
      static void *const t[] = { &&next }; goto *t[0]; }
  next:;
  }
  return acc;
}
int main(void) { printf("%u\n", f(1000)); return 0; }
