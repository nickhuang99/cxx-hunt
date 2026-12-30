// Library feature-test macros ([version.syn] / __cpp_lib_*), -std=c++20
// Typical use: a library gates a feature on a __cpp_lib_* macro; the macro must
// appear in the header that provides the facility (and in <version>).
#include <version>
#include <iostream>
#include <compare>
#include <source_location>
#include <bit>
#include <utility>
int main() {
#ifdef __cpp_lib_three_way_comparison
  std::cout << "three_way=" << __cpp_lib_three_way_comparison << "\n";
#else
  std::cout << "three_way=MISSING\n";
#endif
#ifdef __cpp_lib_source_location
  std::cout << "srcloc=" << __cpp_lib_source_location << "\n";
#else
  std::cout << "srcloc=MISSING\n";
#endif
#ifdef __cpp_lib_bitops
  std::cout << "bitops=" << __cpp_lib_bitops << "\n";
#else
  std::cout << "bitops=MISSING\n";
#endif
#ifdef __cpp_lib_integer_comparison_functions
  std::cout << "intcmp=" << __cpp_lib_integer_comparison_functions << "\n";
#else
  std::cout << "intcmp=MISSING\n";
#endif
#ifdef __cpp_lib_is_constant_evaluated
  std::cout << "is_const_eval=" << __cpp_lib_is_constant_evaluated << "\n";
#else
  std::cout << "is_const_eval=MISSING\n";
#endif
  // feature-test macro must be usable in a preprocessor expression (>= 201907L)
#if defined(__cpp_lib_three_way_comparison) && __cpp_lib_three_way_comparison >= 201907L
  std::cout << "gate=1\n";
#else
  std::cout << "gate=0\n";
#endif
  return 0;
}
