// numeric/random/fisher f distribution/operator cmp — operator==/!= (C++11 [rand.dist.pois.fisher_f])
#include <random>
#include <cstdio>
int main(){
  std::fisher_f_distribution<double> a(3.0,4.0), b(3.0,4.0), c(4.0,3.0);
  std::printf("eq=%d ne=%d pt=%d\n", (int)(a==b), (int)(a!=c), (int)(a.param()==b.param()));
  return 0;
}
