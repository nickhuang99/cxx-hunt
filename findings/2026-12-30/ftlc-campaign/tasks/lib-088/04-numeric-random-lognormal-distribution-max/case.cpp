// numeric/random/lognormal distribution/max — max() is numeric_limits<RealType>::max() (C++11 [rand.dist.norm.lognormal])
#include <random>
#include <cstdio>
#include <limits>
int main(){
  std::lognormal_distribution<double> d(0.0, 1.0);
  std::printf("max=%d iq=%d\n", (int)std::isinf(d.max()) || d.max()==std::numeric_limits<double>::max(), (int)(d.max()==std::numeric_limits<double>::max()));
  std::printf("ge_min=%d\n", (int)(d.max()>=d.min()));
  return 0;
}
