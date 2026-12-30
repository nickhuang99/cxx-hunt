#include <stdio.h>

// Calls with k < 1000000 only write through "to", and the last call only reads through "from".
static int step(int *restrict to, const int *restrict from, int j, int k, int *result) {
  if (k == 1000000) {
    *result = *from;
    return 1;
  }
  to[0] = 0;
  to[j] = k;
  return 0;
}

__attribute__((noinline)) int run(int *m, int j) {
  int result;
  for (int k = 0;; k++)
    if (step(m, m, j, k, &result))
      return result;
}

int main(void) {
  int m = 0;
  int result = run(&m, 0);
  printf("%d (expected 999999)\n", result);
  return result != 999999;
}
