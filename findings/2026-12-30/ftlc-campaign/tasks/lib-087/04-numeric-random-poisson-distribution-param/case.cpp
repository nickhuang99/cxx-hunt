// numeric/random/poisson distribution/param — param() get/set param_type (C++11 [rand.dist.pois.poisson])
#include <random>
#include <cstdio>
int main(){
  std::poisson_distribution<int> d(4.0);
  auto p=d.param();
  std::printf("pt_mean=%g\n", p.mean());
  d.param(std::poisson_distribution<int>::param_type(1.5));
  std::printf("set_mean=%g eq=%d\n", d.mean(), (int)(d.param()==std::poisson_distribution<int>::param_type(1.5)));
  return 0;
}
