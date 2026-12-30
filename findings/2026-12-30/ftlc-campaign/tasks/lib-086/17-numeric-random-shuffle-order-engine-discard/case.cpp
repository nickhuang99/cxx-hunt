// numeric/random/shuffle order engine/discard — discard(n) advances state (C++11 [rand.adapt.shuf.members])
#include <random>
#include <cstdio>
int main(){
  std::shuffle_order_engine<std::minstd_rand, 16> a(21), b(21);
  a.discard(5); for(int i=0;i<5;i++) b();
  std::printf("same=%d\n", (int)(a==b));
  std::printf("next_eq=%d\n", a()==b());
  std::shuffle_order_engine<std::minstd_rand, 16> c(21), d(21);
  c.discard(0); std::printf("zero=%d\n", (int)(c==d));
  return 0;
}
