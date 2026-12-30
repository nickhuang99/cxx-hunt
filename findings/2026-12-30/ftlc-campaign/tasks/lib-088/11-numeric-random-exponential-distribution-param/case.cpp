// numeric/random/exponential distribution/param — param() get/set (C++11 [rand.dist.uni.exponential])
#include <random>
#include <cstdio>
int main(){
  std::exponential_distribution<double> d(1.0);
  auto p=d.param();
  std::printf("pt=%g\n", p.lambda());
  d.param(std::exponential_distribution<double>::param_type(4.0));
  std::printf("set=%g eq=%d\n", d.lambda(), (int)(d.param()==std::exponential_distribution<double>::param_type(4.0)));
  return 0;
}
