#include <stdio.h>
int a[300], *g = a + 101, *h = a;
int main(void) {
  int *p = g, *q = h;
  long j = 0;
  for (long i = 0; i < 100; i++) {
    long k = 100 - i;
    int x = q[i + j];
    p[i] = (x & 1) + (x >> 1 & 1) + (x >> 2 & 1) + (x >> 3 & 1) + (x >> 4 & 1) + 1;
    j = k;
  }
  printf("%d %d\n", a[101], a[102]);
}
