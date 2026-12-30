#include <stdio.h>
int n = 5;
int main(void) {
  int prev, h = 0;
  printf("%d\n", n);
  for (int i = 0; i < n; i++) {
    int v = i | 8;
    if (i > 0 && prev < v)
      h++;
    prev = v;
  }
  printf("%d\n", h);
}
