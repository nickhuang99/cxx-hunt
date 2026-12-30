#include <immintrin.h>

__m128d root(__m128d w, __mmask8 m, __m128d a, __m128d b) {
  return _mm_mask_sqrt_sd(w, m, a, b);
}
