// numeric/random/shuffle order engine/max — static max() (C++11 [rand.adapt.shuf.members])
#include <random>
#include <cstdio>
int main(){
  typedef std::shuffle_order_engine<std::minstd_rand, 16> E;
  std::printf("max=%u eq_base=%d\n", (unsigned)E::max(), (int)(E::max()==std::minstd_rand::max()));
  std::printf("gt_min=%d\n", (int)(E::max()>E::min()));
  return 0;
}
