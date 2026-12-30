#include <random>
#include <cstdio>
int main(){ std::mt19937 g(42);
  unsigned a = g();
  std::mt19937 g2(42);
  printf("%d %u\n", (int)(a == g2()), (unsigned)std::uniform_int_distribution<int>(1, 6)(g)); }
