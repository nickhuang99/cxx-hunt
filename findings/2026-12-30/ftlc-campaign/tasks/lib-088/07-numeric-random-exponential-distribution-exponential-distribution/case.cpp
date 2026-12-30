// numeric/random/exponential distribution/exponential distribution — ctors (lambda) / param_type (C++11 [rand.dist.uni.exponential])
#include <random>
#include <cstdio>
int main(){
  std::exponential_distribution<double> a(2.0), b;
  std::printf("lambda=%g def=%g\n", a.lambda(), b.lambda());
  std::mt19937 g(1); double x=a(g);
  std::printf("nonneg=%d\n", (int)(x>=0.0));
  std::exponential_distribution<double> c(std::exponential_distribution<double>::param_type(5.0));
  std::printf("p=%g\n", c.lambda());
  return 0;
}
