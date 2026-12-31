#include <simd>
#include <cstdio>
int main(){ std::simd::vec<int, 4> a(1); std::simd::vec<int, 4> b = a + a;
  printf("%d\n", (int)b[0]); }
