#include <immintrin.h>
#include <stdint.h>
#include <stdio.h>

__attribute__((noinline))
void update_word(uint64_t *out, __m512i a, __m512i b) {
  uint64_t m = (uint64_t)_mm512_cmpneq_epi8_mask(a, b);
  *out = (*out & 0xffffULL) | (m & ~0xffffULL);
}

int main(void) {
  uint64_t out = 0x123456789abcdef0ULL;
  update_word(&out, _mm512_set1_epi8(1), _mm512_setzero_si512());
  printf("got=0x%016llx expected=0xffffffffffffdef0\n",
         (unsigned long long)out);
  return out != 0xffffffffffffdef0ULL;
}
