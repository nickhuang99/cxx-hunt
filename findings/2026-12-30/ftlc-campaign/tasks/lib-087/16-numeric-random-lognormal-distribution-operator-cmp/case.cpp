// numeric/random/lognormal distribution/operator cmp — operator==/!= (C++11 [rand.dist.norm.lognormal])
#include <random>
#include <cstdio>
int main(){
  std::lognormal_distribution<double> a(1.0,0.5), b(1.0,0.5), c(2.0,0.5);
  std::printf("eq=%d ne=%d\n", (int)(a==b), (int)(a!=c));
  std::printf("pt_eq=%d\n", (int)(a.param()==b.param()));
  return 0;
}
