#include <random>
#include <cstdio>
int main(){ std::philox4x32 g(12345);
  printf("%u %u\n", (unsigned)g(), (unsigned)g()); }
