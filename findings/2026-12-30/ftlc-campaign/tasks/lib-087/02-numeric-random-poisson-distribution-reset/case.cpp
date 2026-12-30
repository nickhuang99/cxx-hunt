// numeric/random/poisson distribution/reset — reset() clears cached state, keeps parameters (C++11 [rand.dist.pois.poisson])
#include <random>
#include <cstdio>
int main(){
  std::mt19937 g(1);
  std::poisson_distribution<int> d(3.0);
  (void)d(g);
  d.reset();
  std::printf("after_reset_mean=%g\n", d.mean());
  std::mt19937 h(1);
  std::poisson_distribution<int> e(3.0);
  std::printf("same_seq_after_reset=%d\n", (int)(d(g)==e(h)));
  return 0;
}
