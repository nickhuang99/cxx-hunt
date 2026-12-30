#include <simd>
#include <cstdio>
int main(){ std::simd::basic_simd<int, 4> a(2); printf("%d\n", a[0]); }
