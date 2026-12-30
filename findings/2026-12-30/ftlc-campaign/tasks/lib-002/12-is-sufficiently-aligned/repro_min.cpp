// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <memory>
#include <cstdio>
int main(){ alignas(16) int x = 0;
  printf("%d %d\n", (int)std::is_sufficiently_aligned<8>(&x), (int)std::is_sufficiently_aligned<32>(&x)); }
