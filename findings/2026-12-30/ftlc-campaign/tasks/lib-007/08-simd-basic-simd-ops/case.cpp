#include <simd>
#include <cstdio>
int main(){ std::simd::basic_simd<float, 4> a(1.0f), b(2.0f);
  auto c = a + b; printf("%.1f\n", (double)c[0]); }
