// numeric/random/exponential distribution/min — min() is 0.0 (C++11 [rand.dist.uni.exponential])
#include <random>
#include <cstdio>
int main(){
  std::exponential_distribution<double> d(1.0);
  std::printf("min=%g zero=%d\n", d.min(), (int)(d.min()==0.0));
  return 0;
}
