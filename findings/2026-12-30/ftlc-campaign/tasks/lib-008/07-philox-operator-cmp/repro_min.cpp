// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <random>
#include <cstdio>
int main(){ std::philox4x32 a(7), b(7), c(8);
  printf("%d %d\n", (int)(a == b), (int)(a == c)); }
