// numeric/random/fisher f distribution/reset — reset() (C++11 [rand.dist.pois.fisher_f])
#include <random>
#include <cstdio>
int main(){
  std::mt19937 g(2);
  std::fisher_f_distribution<double> d(2.0,3.0); (void)d(g); d.reset();
  std::printf("m=%g n=%g\n", d.m(), d.n());
  std::mt19937 h(2); std::fisher_f_distribution<double> e(2.0,3.0);
  std::printf("seq=%d\n", (int)(d(g)==e(h)));
  return 0;
}
