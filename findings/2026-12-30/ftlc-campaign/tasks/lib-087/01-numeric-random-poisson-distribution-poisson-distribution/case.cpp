// numeric/random/poisson distribution/poisson distribution — std::poisson_distribution ctors (C++11 [rand.dist.pois.poisson])
#include <random>
#include <cstdio>
int main(){
  std::mt19937 g(3);
  std::poisson_distribution<int> d(4.0), e;
  std::poisson_distribution<int> f(std::poisson_distribution<int>::param_type(2.5));
  std::printf("mean=%g default=%g param=%g\n", d.mean(), e.mean(), f.mean());
  int x=d(g); std::printf("sample=%d\n", (int)(x>=0));
  return 0;
}
