#include <cstdio>
#include <version>
int main() {
#if defined(__has_include) && __has_include(<version>)
  printf("has_include_version=1\n");
#else
  printf("has_include_version=0\n");
#endif
#if defined(__has_include) && __has_include(<coroutine>)
  printf("has_include_coroutine=1\n");
#else
  printf("has_include_coroutine=0\n");
#endif
#if defined(__has_cpp_attribute) && __has_cpp_attribute(nodiscard) >= 201603L
  printf("has_nodiscard=1\n");
#else
  printf("has_nodiscard=0\n");
#endif
#if defined(__has_cpp_attribute) && __has_cpp_attribute(deprecated) >= 201309L
  printf("has_deprecated=1\n");
#else
  printf("has_deprecated=0\n");
#endif
#if defined(__has_cpp_attribute) && __has_cpp_attribute(no_such_attr_xyz)
  printf("unknown_attr=nonzero\n");
#else
  printf("unknown_attr=0\n");
#endif
#ifdef __cpp_lib_concepts
  printf("lib_concepts=1\n");
#else
  printf("lib_concepts=0\n");
#endif
}
