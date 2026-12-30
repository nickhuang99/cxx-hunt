// numeric/random/shuffle order engine/base — base() get/set underlying engine (C++11 [rand.adapt.shuf.members])
#include <random>
#include <cstdio>
int main(){
  std::shuffle_order_engine<std::minstd_rand, 16> e(3);
  std::printf("base_eq=%d\n", (int)(e.base()==std::minstd_rand(3)));
  std::minstd_rand base(99);
  std::shuffle_order_engine<std::minstd_rand, 16> f(base);
  std::printf("ctor_base=%d\n", (int)(f.base()==base));
  std::printf("base_ref=%d\n", (int)(&f.base()!=nullptr));
  return 0;
}
