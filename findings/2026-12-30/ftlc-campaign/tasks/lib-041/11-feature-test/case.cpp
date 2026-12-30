// Feature testing (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/feature_test.html
#include <version>
#include <cstdio>
int main(){
#ifdef __cpp_lib_ranges
  bool a = true;
#else
  bool a = false;
#endif
#ifdef __cpp_lib_concepts
  bool b = true;
#else
  bool b = false;
#endif
#ifdef __cpp_lib_optional
  bool c = true;
#else
  bool c = false;
#endif
  printf("%d %d %d\n", (int)a, (int)b, (int)c); return 0; }
