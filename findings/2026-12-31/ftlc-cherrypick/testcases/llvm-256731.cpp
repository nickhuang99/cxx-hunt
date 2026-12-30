#include <stdio.h>

static char g[1];
volatile int vz = 0;

int main(void) {
  char loc[9];
  int c = vz;                  /* 0 at run time, so p points into loc */
  char *p = c ? g : loc;
  int left = c ? 1 : 9;
  for (int i = 0; i < 5 && left > 1; i++) {
    p++;
    left--;
  }
  /* p == loc + 5: 4 bytes are left.  Type 2 is a lower bound, so it must be <= 4. */
  size_t s = __builtin_object_size(p, 2);
  printf("%zu\n", s);
  fflush(stdout);
  if (s > 4)
    __builtin_abort();
  return 0;
}
