// numeric/random/discrete distribution/reset — reset() keeps weights (C++11 [rand.dist.samp.discrete])
#include <random>
#include <cstdio>
int main(){
  std::mt19937 g(1);
  std::discrete_distribution<int> d{1,2,3};
  (void)d(g); d.reset();
  auto p=d.probabilities();
  std::printf("w=%zu sum=%g\n", p.size(), p[0]+p[1]+p[2]);
  std::mt19937 h(1); std::discrete_distribution<int> e{1,2,3};
  std::printf("seq=%d\n", (int)(d(g)==e(h)));
  return 0;
}
