// numeric/random/lognormal distribution/param — param() get/set (C++11 [rand.dist.norm.lognormal])
#include <random>
#include <cstdio>
int main(){
  std::lognormal_distribution<double> d(1.0, 0.5);
  auto p=d.param();
  std::printf("pt=%g,%g\n", p.m(), p.s());
  d.param(std::lognormal_distribution<double>::param_type(2.0, 1.0));
  std::printf("eq=%d now=%g,%g\n", (int)(d.param()==std::lognormal_distribution<double>::param_type(2.0,1.0)), d.m(), d.s());
  return 0;
}
