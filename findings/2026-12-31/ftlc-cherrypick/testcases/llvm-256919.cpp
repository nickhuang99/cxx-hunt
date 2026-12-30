#include <stdio.h>

signed char a[8] = {0, 100};
unsigned short b[8], d;

void f(void)
{
  int x0 = a[0] + 1, x1 = a[1] * 3, x2 = a[2] + 1, x3 = a[3] + 1;
  d = (x0 ^ b[0]) + (x1 ^ b[1]) + (x2 ^ b[2]) + (x3 ^ b[3])
      + (a[4] ^ b[4]) + (a[5] ^ b[5]) + (a[6] ^ b[6]) + (a[7] ^ b[7])
      + (unsigned char)x0 + (unsigned char)x1 + (unsigned char)x2 + (unsigned char)x3;
}

int main(void)
{
  f();
  printf("%d\n", d);
  return 0;
}
