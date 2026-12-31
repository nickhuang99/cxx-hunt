#include <simd>
#include <cstdio>
int main(){ using V = std::simd<int>; V a(1), b(2); auto c = a + b; std::printf("%d\n", c[0]); }
