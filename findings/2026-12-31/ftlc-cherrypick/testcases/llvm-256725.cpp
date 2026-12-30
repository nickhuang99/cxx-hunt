#include <immintrin.h>
#include <stdio.h>

__attribute__((noinline)) __m256i widen_and_raw(const void *p) {
  __m256i wide = _mm256_cvtepu16_epi64(_mm_loadl_epi64(p));
  __m128i raw = _mm_loadu_si128(p);
  return _mm256_inserti128_si256(wide, raw, 1);
}

int main(void) {
  static const unsigned char b[16] = {1, 2,  3,  4,  5,  6,  7,  8,
                                      9, 10, 11, 12, 13, 14, 15, 16};
  unsigned long long r[4];
  _mm256_storeu_si256((void *)r, widen_and_raw(b));
  printf("%llx %llx %llx %llx\n", r[0], r[1], r[2], r[3]);
  return r[0] != 0x201 || r[1] != 0x403 || r[2] != 0x807060504030201 ||
         r[3] != 0x100f0e0d0c0b0a09;
}
