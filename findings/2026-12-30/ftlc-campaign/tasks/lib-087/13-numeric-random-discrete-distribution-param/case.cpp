// numeric/random/discrete distribution/param — param() get/set (C++11 [rand.dist.samp.discrete])
#include <random>
#include <cstdio>
int main(){
  std::discrete_distribution<int> d{1,2};
  auto p=d.param();
  std::printf("n=%zu\n", p.probabilities().size());
  d.param(std::discrete_distribution<int>::param_type{1,1,1});
  std::printf("grow=%zu eq=%d\n", d.param().probabilities().size(), (int)(d.param()==std::discrete_distribution<int>::param_type{1,1,1}));
  return 0;
}
