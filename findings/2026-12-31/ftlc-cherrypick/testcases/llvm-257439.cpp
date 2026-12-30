#include <stdio.h>
int a = 1;
extern int b __attribute__((alias("a")));
int main(void) {
  int r = &a == &b;
  printf("%d %d\n", r, (&a == &b) ? 1 : 0);
  return 0;
}
