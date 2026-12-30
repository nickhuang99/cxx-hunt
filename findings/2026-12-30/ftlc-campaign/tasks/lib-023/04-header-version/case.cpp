#include <version>
#include <cstdio>
// presence of macros in <version> only (values differ per known #701 / #1619)
int main(){
  int n = 0;
#ifdef __cpp_lib_concepts
  ++n;
#endif
#ifdef __cpp_lib_ranges
  ++n;
#endif
#ifdef __cpp_lib_span
  ++n;
#endif
#ifdef __cpp_lib_format
  ++n;
#endif
#ifdef __cpp_lib_bitops
  ++n;
#endif
#ifdef __cpp_lib_bit_cast
  ++n;
#endif
#ifdef __cpp_lib_barrier
  ++n;
#endif
#ifdef __cpp_lib_latch
  ++n;
#endif
#ifdef __cpp_lib_semaphore
  ++n;
#endif
#ifdef __cpp_lib_jthread
  ++n;
#endif
#ifdef __cpp_lib_source_location
  ++n;
#endif
#ifdef __cpp_lib_three_way_comparison
  ++n;
#endif
#ifdef __cpp_lib_chrono
  ++n;
#endif
#ifdef __cpp_lib_coroutine
  ++n;
#endif
#ifdef __cpp_lib_is_invocable
  ++n;
#endif
#ifdef __cpp_lib_int_pow2
  ++n;
#endif
#ifdef __cpp_lib_constexpr_numeric
  ++n;
#endif
#ifdef __cpp_lib_integer_sequence
  ++n;
#endif
#ifdef __cpp_lib_atomic_ref
  ++n;
#endif
#ifdef __cpp_lib_assume_aligned
  ++n;
#endif
  std::printf("present=%d\n", n);
#ifdef __STDC_VERSION__
  std::printf("stdc=1\n");
#else
  std::printf("stdc=0\n");
#endif
}
