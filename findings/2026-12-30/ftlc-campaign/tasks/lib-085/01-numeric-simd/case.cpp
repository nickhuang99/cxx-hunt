// numeric/simd — <simd> (C++26, P1928 Data-parallel types); in -std=c++11 the header must not
// provide std::simd (gcc/clang: header exists but only guards the C++26 types; ftlc: no header at all)
#include <simd>
#include <cstdio>
int main(){
  std::simd<float> v;
  std::printf("size=%zu first=%g\n", v.size(), v[0]);
  return 0;
}
