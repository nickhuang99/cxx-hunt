// numeric/random/exponential distribution/operator cmp — operator==/!= (C++11 [rand.dist.uni.exponential])
#include <random>
#include <cstdio>
int main(){
  std::exponential_distribution<double> a(1.5), b(1.5), c(2.0);
  std::printf("eq=%d ne=%d pt=%d\n", (int)(a==b), (int)(a!=c), (int)(a.param()==b.param()));
  return 0;
}
