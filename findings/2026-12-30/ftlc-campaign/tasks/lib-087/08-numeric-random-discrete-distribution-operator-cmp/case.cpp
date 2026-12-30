// numeric/random/discrete distribution/operator cmp — operator==/!= (C++11 [rand.dist.samp.discrete])
#include <random>
#include <cstdio>
int main(){
  std::discrete_distribution<int> a{1,2,3}, b{1,2,3}, c{3,2,1};
  std::printf("eq=%d ne=%d\n", (int)(a==b), (int)(a!=c));
  a.param(std::discrete_distribution<int>::param_type{0.5,0.5});
  std::printf("param_eq=%d\n", (int)(a==std::discrete_distribution<int>({0.5,0.5})));
  return 0;
}
