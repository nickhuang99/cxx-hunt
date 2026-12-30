// numeric/random/fisher f distribution/fisher f distribution — ctors (m, n) / param_type (C++11 [rand.dist.pois.fisher_f])
#include <random>
#include <cstdio>
int main(){
  std::fisher_f_distribution<double> a(3.0,4.0), b;
  std::printf("m=%g n=%g def=%g,%g\n", a.m(), a.n(), b.m(), b.n());
  std::mt19937 g(1); double v=a(g);
  std::printf("pos=%d\n", (int)(v>=0.0));
  std::fisher_f_distribution<double> c(std::fisher_f_distribution<double>::param_type(5.0,6.0));
  std::printf("pt=%g,%g\n", c.m(), c.n());
  return 0;
}
