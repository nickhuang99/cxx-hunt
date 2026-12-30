// numeric/random/shuffle order engine/min — static min() (C++11 [rand.adapt.shuf.members])
#include <random>
#include <cstdio>
int main(){
  typedef std::shuffle_order_engine<std::minstd_rand, 16> E;
  std::printf("min=%u eq_base=%d\n", (unsigned)E::min(), (int)(E::min()==std::minstd_rand::min()));
  std::printf("static_vs_obj=%d\n", (int)(E(1).min()==E::min()));
  return 0;
}
