#include <stdio.h>
typedef int m31 __attribute__((matrix_type(3, 1)));
int main(void) {
  m31 a = {1, 2, 3};
  m31 b = (m31){4, 5, 6};
  m31 arr[2] = {{1, 2, 3}, {4, 5, 6}};
  printf("a:  %d %d %d   (expected 1 2 3)\n", a[0][0], a[1][0], a[2][0]);
  printf("b:  %d %d %d   (expected 4 5 6)\n", b[0][0], b[1][0], b[2][0]);
  printf("arr:%d %d %d   (expected 1 2 3)\n", arr[0][0][0], arr[0][1][0], arr[0][2][0]);
  return 0;
}
