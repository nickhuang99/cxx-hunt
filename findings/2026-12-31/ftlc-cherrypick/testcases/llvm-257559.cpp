#include <stdio.h>

__attribute__((noinline)) float f(const unsigned short *p) {
  return (float)(*p & 255);
}

int main(void) {
  unsigned short x = 0x9281;
  printf("%g\n", f(&x));
}
