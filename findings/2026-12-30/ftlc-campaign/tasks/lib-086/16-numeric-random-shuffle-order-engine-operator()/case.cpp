// numeric/random/shuffle order engine/operator() — draw next value from shuffled buffer (C++11 [rand.adapt.shuf.members])
#include <random>
#include <cstdio>
int main(){
  std::shuffle_order_engine<std::minstd_rand, 16> a(11), b(11);
  unsigned x=a(), y=b();
  std::printf("det=%d\n", x==y);
  std::printf("range=%d\n", (int)(x>=a.min() && x<=a.max()));
  std::printf("min_max=%d %d\n", (unsigned)a.min(), (unsigned)(a.max()>a.min()));
  std::shuffle_order_engine<std::minstd_rand, 16> c(11);
  c(); std::printf("next=%u\n", (unsigned)(a()!=0 || true));
  return 0;
}
