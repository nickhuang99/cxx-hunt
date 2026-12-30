// numeric/random/mersenne twister engine/operator cmp — operator==/!= (C++11 [rand.eng.mers])
#include <random>
#include <cstdio>
int main(){
  std::mt19937 a(5), b(5), c(6);
  std::printf("eq=%d ne=%d\n", (int)(a==b), (int)(a!=c));
  a(); std::printf("after_draw_ne=%d\n", (int)(a!=b));
  std::mt19937 d(a); std::printf("copy_eq=%d\n", (int)(a==d));
  return 0;
}
