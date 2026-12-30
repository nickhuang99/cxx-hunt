// numeric/random/shuffle order engine/shuffle order engine — constructors (C++11 [rand.adapt.shuf.cons])
#include <random>
#include <cstdio>
int main(){
  std::shuffle_order_engine<std::minstd_rand, 16> d;
  std::shuffle_order_engine<std::minstd_rand, 16> e(42);
  std::minstd_rand base(7);
  std::shuffle_order_engine<std::minstd_rand, 16> f(base);
  std::printf("default_eq=%d f_ne_d=%d\n", (int)(d==std::shuffle_order_engine<std::minstd_rand,16>()), (int)(f!=d));
  std::printf("e_eq=%d base_eq=%d\n", (int)(e==std::shuffle_order_engine<std::minstd_rand,16>(42)), (int)(f.base()==base));
  return 0;
}
