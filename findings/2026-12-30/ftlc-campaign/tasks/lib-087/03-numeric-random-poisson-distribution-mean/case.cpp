// numeric/random/poisson distribution/mean — mean() accessor (C++11 [rand.dist.pois.poisson])
#include <random>
#include <cstdio>
int main(){
  std::poisson_distribution<int> d(4.5);
  std::printf("mean=%g eq=%d\n", d.mean(), (int)(d.mean()==4.5));
  d.param(std::poisson_distribution<int>::param_type(2.0));
  std::printf("after_param=%g\n", d.mean());
  return 0;
}
