// numeric/random/lognormal distribution/lognormal distribution — ctors (m, s) and param_type (C++11 [rand.dist.norm.lognormal])
#include <random>
#include <cstdio>
int main(){
  std::lognormal_distribution<double> d(0.0,1.0), e;
  std::lognormal_distribution<double> f(std::lognormal_distribution<double>::param_type(2.0,0.5));
  std::printf("m=%g s=%g def=%g,%g p=%g,%g\n", d.m(), d.s(), e.m(), e.s(), f.m(), f.s());
  std::mt19937 g(1); double x=d(g);
  std::printf("positive=%d\n", (int)(x>0.0));
  return 0;
}
