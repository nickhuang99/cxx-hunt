// numeric/random/lognormal distribution/reset — reset() (C++11 [rand.dist.norm.lognormal])
#include <random>
#include <cstdio>
int main(){
  std::mt19937 g(3);
  std::lognormal_distribution<double> d(0.5, 1.0); (void)d(g); d.reset();
  std::printf("m=%g s=%g\n", d.m(), d.s());
  std::mt19937 h(3); std::lognormal_distribution<double> e(0.5,1.0);
  std::printf("seq=%d\n", (int)(d(g)==e(h)));
  return 0;
}
