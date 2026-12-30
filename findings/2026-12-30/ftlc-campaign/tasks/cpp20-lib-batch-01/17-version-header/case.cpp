#include <version>
#include <cstdio>
int main() {
#if defined(__cpp_lib_span)
  long span = (long)__cpp_lib_span;
#else
  long span = -1;
#endif
#if defined(__cpp_lib_concepts)
  long conc = (long)__cpp_lib_concepts;
#else
  long conc = -1;
#endif
#if defined(__cpp_lib_three_way_comparison)
  long tw = (long)__cpp_lib_three_way_comparison;
#else
  long tw = -1;
#endif
  printf("span=%ld concepts=%ld threeway=%ld\n", span, conc, tw);
  return 0;
}
