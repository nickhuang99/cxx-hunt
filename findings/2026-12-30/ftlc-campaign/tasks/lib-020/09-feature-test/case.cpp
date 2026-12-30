// feature_test — __has_cpp_attribute + C++20 feature-test macros thresholds
#include <coroutine>
#include <ranges>
#include <concepts>
#include <bit>
#include <cstdio>
int main() {
  int flags = 0;
#if __has_cpp_attribute(nodiscard) >= 201603L
  flags |= 1;
#endif
#if __has_cpp_attribute(maybe_unused) >= 201603L
  flags |= 2;
#endif
#if __has_cpp_attribute(likely) >= 201803L
  flags |= 4;
#endif
#if defined(__cpp_lib_coroutine) && __cpp_lib_coroutine >= 201902L
  flags |= 8;
#endif
#if defined(__cpp_lib_ranges) && __cpp_lib_ranges >= 201911L
  flags |= 16;
#endif
#if defined(__cpp_lib_concepts) && __cpp_lib_concepts >= 202002L
  flags |= 32;
#endif
#if defined(__cpp_lib_bitops) && __cpp_lib_bitops >= 201907L
  flags |= 64;
#endif
  std::printf("flags=%d\n", flags);
  return flags == 127 ? 0 : 1;
}
