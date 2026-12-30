// numeric/random/exponential distribution/operator() — sample + params overload (C++11 [rand.dist.uni.exponential])
#include <random>
#include <cstdio>
int main(){
  std::mt19937 g(6);
  std::exponential_distribution<double> d(1.0);
  double a=d(g);
  double b=d(g, std::exponential_distribution<double>::param_type(10.0));
  std::printf("nonneg=%d ld_kept=%g\n", (int)(a>=0.0 && b>=0.0), d.lambda());
  std::printf("distinct_obj=%d\n", (int)(d.param()==std::exponential_distribution<double>::param_type(1.0)));
  return 0;
}
