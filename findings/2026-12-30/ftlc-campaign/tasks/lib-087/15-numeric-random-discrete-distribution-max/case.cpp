// numeric/random/discrete distribution/max — max() is n-1 where n = probabilities().size() (C++11 [rand.dist.samp.discrete])
#include <random>
#include <cstdio>
int main(){
  std::discrete_distribution<int> d{1,1,1,1};
  std::printf("max=%d eq=%d\n", d.max(), (int)(d.max()==3));
  std::discrete_distribution<int> e{{2,2}};
  std::printf("e=%d\n", e.max());
  return 0;
}
