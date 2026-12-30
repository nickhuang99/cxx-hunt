#include <version>
#include <cstdio>
#include <cstddef>
int main(){
#if __has_include(<version>)
  printf("hi_version=1\n");
#else
  printf("hi_version=0\n");
#endif
  printf("attr_nodiscard=%d\n", (int)__has_cpp_attribute(nodiscard));
  printf("attr_maybe_unused=%d\n", (int)__has_cpp_attribute(maybe_unused));
  printf("attr_likely=%d\n", (int)__has_cpp_attribute(likely));
  printf("attr_deprecated=%d\n", (int)__has_cpp_attribute(deprecated));
  printf("attr_no_unique_address=%d\n", (int)__has_cpp_attribute(no_unique_address));
  printf("attr_likely_exp=%d\n", (int)__has_cpp_attribute(likely));
  printf("has_cpp_attrs=%d\n", (int)__has_cpp_attribute(fallthrough));
  printf("cpp=%ld\n", (long)__cplusplus);
#ifdef __cpp_lib_concepts
  printf("concepts=1\n");
#else
  printf("concepts=0\n");
#endif
#ifdef __cpp_inline_variables
  printf("inline_vars=1\n");
#else
  printf("inline_vars=0\n");
#endif
#ifdef __cpp_constexpr
  printf("constexpr=1\n");
#else
  printf("constexpr=0\n");
#endif
#ifdef __cpp_char8_t
  printf("char8=1\n");
#else
  printf("char8=0\n");
#endif
#ifdef __cpp_impl_coroutine
  printf("implcoro=1\n");
#else
  printf("implcoro=0\n");
#endif
#ifdef __cpp_consteval
  printf("consteval=1\n");
#else
  printf("consteval=0\n");
#endif
}
