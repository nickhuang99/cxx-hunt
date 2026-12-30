// std::experimental::simd_mask (C++14) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/experimental/simd/simd_mask.html
#include <experimental/simd>
#include <cstdio>
int main(){ std::experimental::native_simd<int> v(2);
  printf("%d\n", (int)v[0]); return 0; }
