#include <version>
#include <cstdio>
int main() {
#ifdef __cpp_lib_concepts
  printf("concepts=%ld\n", (long)__cpp_lib_concepts);
#else
  printf("concepts=missing\n");
#endif
#ifdef __cpp_lib_ranges
  printf("ranges=%ld\n", (long)__cpp_lib_ranges);
#else
  printf("ranges=missing\n");
#endif
#ifdef __cpp_lib_integer_comparison_functions
  printf("intcmp=%ld\n", (long)__cpp_lib_integer_comparison_functions);
#else
  printf("intcmp=missing\n");
#endif
#ifdef __cpp_lib_constexpr_type_traits
  printf("constexpr_tt=%ld\n", (long)__cpp_lib_constexpr_type_traits);
#else
  printf("constexpr_tt=missing\n");
#endif
}
