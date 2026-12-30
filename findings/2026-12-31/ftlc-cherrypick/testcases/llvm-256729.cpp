#include <immintrin.h>

__m128h mul(const __m128h *a, __m128h b) {
  return _mm_fmul_sch(*a, b);
}
