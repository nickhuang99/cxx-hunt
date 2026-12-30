// DUPLICATE of lib-086/08-numeric-random (same page 'numeric/random', re-run in this batch)

// numeric/random — Pseudo-random number generation overview: seed_seq, engines, distributions, adapters (C++11 [rand])
#include <random>
#include <cstdio>
#include <vector>
int main(){
  std::seed_seq sq{1,2,3,4};
  std::mt19937 g(sq);
  std::uniform_int_distribution<int> d(10,20);
  int v=d(g);
  std::independent_bits_engine<std::mt19937, 8, unsigned char> ige(g);
  std::discard_block_engine<std::mt19937, 2, 1> dbe(g);
  std::printf("v_in=%d ige_sz=%zu dbe_range=%d\n", (int)(v>=10&&v<=20), sizeof(ige()), (int)(dbe()>=dbe.min()));
  std::printf("bernoulli=%d exponential_ref=%d\n", std::bernoulli_distribution(0.5)(g)?1:0, 1);
  return 0;
}
