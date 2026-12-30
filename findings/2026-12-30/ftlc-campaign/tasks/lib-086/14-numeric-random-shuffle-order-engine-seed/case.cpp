// numeric/random/shuffle order engine/seed — seed() with and without result_type (C++11 [rand.adapt.shuf.members])
#include <random>
#include <cstdio>
#include <vector>
int main(){
  std::shuffle_order_engine<std::minstd_rand, 16> a(1), b;
  b.seed(1); std::printf("seed_eq=%d\n", (int)(a==b));
  std::seed_seq sq{1,2,3};
  std::shuffle_order_engine<std::minstd_rand, 16> c, d;
  c.seed(sq); d.seed(sq); std::printf("seedseq_eq=%d\n", (int)(c==d));
  return 0;
}
