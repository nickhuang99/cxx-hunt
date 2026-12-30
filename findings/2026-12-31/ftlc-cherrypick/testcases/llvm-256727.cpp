#include <stdio.h>

__attribute__((noinline)) void clamp(float *restrict o, const float *restrict a, int n) {
  for (int i = 0; i < n; i++) {
    float t = 0.0f - a[i];
    o[i] = t > -4.0f ? t : -4.0f;
  }
}

int main(void) {
  float a[64] = {0}, o[64];
  clamp(o, a, 64);
  printf("%g\n", o[0]);
  return 0;
}
