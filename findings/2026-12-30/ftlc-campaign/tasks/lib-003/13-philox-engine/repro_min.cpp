// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <random>
#include <cstdio>
int main(){ std::philox4x32 g(12345);
  printf("%u %u\n", (unsigned)g(), (unsigned)g()); }
