// numeric/random/discrete distribution/min — min() is 0 (C++11 [rand.dist.samp.discrete])
#include <random>
#include <cstdio>
int main(){
  std::discrete_distribution<int> d{1,1};
  std::printf("min=%d zero=%d\n", d.min(), (int)(d.min()==0));
  return 0;
}
