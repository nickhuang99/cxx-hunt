// numeric/random/lognormal distribution/params — m() and s() accessors (C++11 [rand.dist.norm.lognormal])
#include <random>
#include <cstdio>
int main(){
  std::lognormal_distribution<double> d(1.25, 0.75);
  std::printf("m=%g s=%g\n", d.m(), d.s());
  d.param(std::lognormal_distribution<double>::param_type(0.0, 2.0));
  std::printf("set=%g,%g\n", d.m(), d.s());
  return 0;
}
