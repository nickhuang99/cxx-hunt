#include <stdio.h>

__attribute__((noinline))
unsigned f(unsigned x) {
  x = (x & 0x55555555u) + ((x >> 1) & 0x55555555u);
  x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
  x = (x & 0x0F0F0F0Fu) + ((x >> 4) & 0x0F0F0F0Fu);
  x = (x & 0x00FF00FFu) + (x >> 8);
  return (x & 0x0000FFFFu) + (x >> 16);
}

int main(void) {
  unsigned r = f(0x00010000u);
  printf("f(0x00010000u) = %u (expected 257)\n", r);
  return r == 257u ? 0 : 1;
}
