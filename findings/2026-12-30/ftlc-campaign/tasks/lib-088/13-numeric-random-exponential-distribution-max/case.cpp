// numeric/random/exponential distribution/max — max() is numeric_limits<RealType>::max() (C++11 [rand.dist.uni.exponential])
#include <random>
#include <cstdio>
#include <limits>
int main(){
  std::exponential_distribution<double> d(1.0);
  std::printf("max=%d eq=%d\n", (int)std::isinf(d.max())||d.max()==std::numeric_limits<double>::max(), (int)(d.max()==std::numeric_limits<double>::max()));
  return 0;
}
