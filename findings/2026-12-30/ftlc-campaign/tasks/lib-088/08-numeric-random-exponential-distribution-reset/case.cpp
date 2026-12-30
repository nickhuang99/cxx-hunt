// numeric/random/exponential distribution/reset — reset() keeps lambda (C++11 [rand.dist.uni.exponential])
#include <random>
#include <cstdio>
int main(){
  std::mt19937 g(4);
  std::exponential_distribution<double> d(1.0); (void)d(g); d.reset();
  std::printf("lambda=%g\n", d.lambda());
  std::mt19937 h(4); std::exponential_distribution<double> e(1.0);
  std::printf("seq=%d\n", (int)(d(g)==e(h)));
  return 0;
}
