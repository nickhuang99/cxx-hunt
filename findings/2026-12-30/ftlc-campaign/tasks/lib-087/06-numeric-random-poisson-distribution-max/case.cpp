// numeric/random/poisson distribution/max — max() is numeric_limits<IntType>::max() (C++11 [rand.dist.pois.poisson])
#include <random>
#include <cstdio>
#include <limits>
int main(){
  std::poisson_distribution<int> d(4.0);
  std::printf("max=%d iq=%d\n", d.max(), (int)(d.max()==std::numeric_limits<int>::max()));
  std::printf("ge_min=%d\n", (int)(d.max()>=d.min()));
  return 0;
}
