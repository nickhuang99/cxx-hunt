#include <limits.h>
#include <stdio.h>
int i, x = -5, y = 2;
long g;
int main(void) {
  long s = (long)x + y;
  if ((unsigned long)(s - INT_MIN) > UINT_MAX)
    return 0;
  int r = s;
  g = r;
  if (r) {
    i = r;
    printf("%ld %lu\n", (long)r, (unsigned long)(unsigned)r);
  }
  return 0;
}
