#include <stdio.h>

unsigned long a[2] = {1, 512};
unsigned o[4];
int n = 1;

int main(void) {
  unsigned b[4] = {a[0], 0, a[1] >> 8, 0};
  for (int j = 0; j < n; j++)
    for (int i = 0; i < 4; i++)
      b[i] = (b[i] ^ (b[i] << 2)) + 3;
  for (int i = 0; i < 4; i++)
    o[i] = b[i];
  printf("%u %lu\n", o[2], a[0] + a[1]);
  return 0;
}
