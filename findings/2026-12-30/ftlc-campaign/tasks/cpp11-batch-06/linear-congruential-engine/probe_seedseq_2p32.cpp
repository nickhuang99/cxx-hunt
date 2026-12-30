// known #1002 item 1: lcg modulus 2^32 seed_seq length k=ceil(log2(m)/32)=1 -> k+3=4 words
#include <random>
#include <cstdio>
int main(){ std::seed_seq s{1,2,3}; std::linear_congruential_engine<unsigned long,5,1,4294967296UL> e(s);
  unsigned long a=e(); unsigned long b=e(); std::printf("%lu %lu\n", a, b); return 0; }
