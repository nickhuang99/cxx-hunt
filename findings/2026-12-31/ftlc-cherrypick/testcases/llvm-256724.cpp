#include <immintrin.h>
#include <stdio.h>

// Number of big-endian 32-bit words with the top bit set.
__attribute__((noinline)) int count_negative_be(const unsigned char *p) {
  __m128i swap = _mm_setr_epi8(3, 2, 1, 0, 7, 6, 5, 4, 11, 10, 9, 8, 15, 14, 13, 12);
  __m128i x = _mm_shuffle_epi8(_mm_loadu_si128((const __m128i *)p), swap);
  return __builtin_popcount(_mm_movemask_ps(_mm_castsi128_ps(x)));
}

int main(void) {
  unsigned char p[16] = {0x80, 0, 0, 1, 0, 0, 0, 1, 0x80, 0, 0, 2, 0, 0, 0, 2};
  printf("%d\n", count_negative_be(p));
  return 0;
}
