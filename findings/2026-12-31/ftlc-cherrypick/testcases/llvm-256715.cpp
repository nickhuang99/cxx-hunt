#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
  int *p = malloc(1 << 20), *q = malloc(1 << 20);
  *p = 1;
  *q = argc + 1;                   // 2 without arguments
  int *larger = *p > *q ? p : q;   // q
  int *smaller = *p > *q ? q : p;  // p
  puts("free the smaller number");
  free(smaller);
  int result = *larger;
  puts("read the larger number");
  if (argc < 2) printf("%d (expected 2)\n", result);
  free(q);
}
