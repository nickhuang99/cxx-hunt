// numeric/random/shuffle order engine/operator cmp — operator==/!= (C++11 [rand.adapt.shuf])
#include <random>
#include <cstdio>
int main(){
  std::shuffle_order_engine<std::minstd_rand, 16> a(5), b(5);
  std::printf("eq=%d ne=%d\n", (int)(a==b), (int)(a!=b));
  a(); std::printf("after_draw_eq=%d\n", (int)(a==b));
  std::shuffle_order_engine<std::minstd_rand, 16> c(a);
  std::printf("copy_eq=%d\n", (int)(a==c));
  return 0;
}
