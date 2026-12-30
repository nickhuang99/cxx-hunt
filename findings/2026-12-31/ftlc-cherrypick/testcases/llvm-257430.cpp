#include <stdio.h>
unsigned char a = 0;
unsigned b = 256;
int main(void) {
  unsigned c = a | 0xffffff00;
  if (a == 0 && b % 256 == 0)
    printf("%d %x\n", b > c, c);
  return 0;
}
