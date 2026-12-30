#include <stdio.h>
float a;
float *q = &a;
int c = 1;
int main(void) {
  int b = 3;
  *q = 5;
  int x = *(int *)(c ? (void *)&b : &a);
  float y = a;
  *q = 0;
  printf("%d %g\n", x, y);
}
